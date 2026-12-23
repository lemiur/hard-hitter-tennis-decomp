// plant.c -- the comparison's own test: right answers must pass, and planted mistakes must be reported
//
//   plant        run it on match and on compare.py; exit code 0 when both are right about everything
//
// A mistake can be reported, be wrongly accepted, or get no verdict at all, because something did not compile or run.
// Only the first is a pass. The other two print what the program said.
//
// A mistake that leaves every function as it is, in the constants of a file as a whole, is for compare.py alone: `gate`.
// Another kind of case is right, but written in another form than the original: match has to say so, and in which form.
//
// tools/test/src holds functions that are known to match. tools/test/cases.txt lists the mistakes.

#include <ctype.h>
#include <sys/stat.h>
#include <sys/wait.h>

#include "elf.h"

enum { MAX_CASES = 400, MAX_EDITS = 8, JOBS = 6 };
enum { REPORTED, ACCEPTED, NO_VERDICT, RESULTS };

typedef struct {
    char *from, *to;
    int all;
} Edit;

typedef struct {
    char *name, *file, *want, *note;                         // note: the code still matches, and match has to say this
    Edit edit[MAX_EDITS];
    int nedits, gate;                                        // gate: only compare.py has such lines
} Case;

static Case cases[MAX_CASES];
static int ncases;
static char work[64] = "/dev/shm/hh-plant.XXXXXX";

static char *unescape(char *s)
{
    char *out = s;
    for (char *p = s; *p; p++) {
        if (*p == '\\' && p[1]) {
            p++;
            *out++ = *p == 'n' ? '\n' : *p;
        } else {
            *out++ = *p;
        }
    }
    *out = 0;
    return s;
}

static void read_cases(void)
{
    char *text = read_file(hh_path("tools/test/cases.txt"), NULL), *next;
    if (!text) {
        die("can't read tools/test/cases.txt");
    }
    for (char *line = text; line && *line; line = next) {
        if ((next = strchr(line, '\n'))) {
            *next++ = 0;
            if (next - line > 1 && next[-2] == '\r') {
                next[-2] = 0;
            }
        }
        char *rest = strchr(line, ' ');
        if (line[0] == '#' || !rest) {
            if (!strcmp(line, "to")) {                       // replace by nothing
                cases[ncases - 1].edit[cases[ncases - 1].nedits - 1].to = "";
            }
            continue;
        }
        *rest++ = 0;
        Case *c = ncases ? &cases[ncases - 1] : NULL;
        if (!strcmp(line, "case") && ncases < MAX_CASES) {
            cases[ncases++].name = rest;
        } else if (c && !strcmp(line, "file")) {
            c->file = rest;
        } else if (c && (!strcmp(line, "want") || !strcmp(line, "gate"))) {
            c->want = rest;
            c->gate = line[0] == 'g';
        } else if (c && !strcmp(line, "note")) {
            c->note = rest;
        } else if (c && (!strcmp(line, "change") || !strcmp(line, "all")) && c->nedits < MAX_EDITS) {
            c->edit[c->nedits++] = (Edit) {unescape(rest), "", line[0] == 'a'};
        } else if (c && c->nedits && !strcmp(line, "to")) {
            c->edit[c->nedits - 1].to = unescape(rest);
        } else {
            die("cases.txt: can't use the line \"%s %s\"", line, rest);
        }
    }
}

static char *replace(const char *text, const Edit *e, const char *name)
{
    size_t n = strlen(text), from = strlen(e->from), to = strlen(e->to), count = 0;
    for (const char *p = text; (p = strstr(p, e->from)); p += from) {
        count++;
    }
    if (!count) {
        die("cases.txt: \"%s\": the file has no \"%s\"", name, e->from);
    }
    char *out = xalloc(n + count * to + 1), *o = out;
    for (const char *p; (p = strstr(text, e->from));) {
        o = mempcpy(o, text, (size_t) (p - text));
        o = mempcpy(o, e->to, to);
        text = p + from;
        if (!e->all) {
            break;
        }
    }
    strcpy(o, text);
    return out;
}

static void make_dirs(char *path)
{
    for (char *p = path + 1; (p = strchr(p, '/')); p++) {
        *p = 0;
        mkdir(path, 0755);
        *p = '/';
    }
}

// Does some line of the output begin with these words?
static int has_line(const char *text, const char *want)
{
    for (const char *line = text; line && *line; line = (line = strchr(line, '\n')) ? line + 1 : NULL) {
        const char *a = line, *b = want;
        while (*a == ' ') {
            a++;
        }
        while (*b && *a && (*a == *b || (isspace((unsigned char) *a) && isspace((unsigned char) *b)))) {
            if (*b == ' ') {
                while (*a == ' ') {
                    a++;
                }
                b++;
            } else {
                a++;
                b++;
            }
        }
        if (!*b && (*a == ' ' || *a == ':' || *a == '\n' || !*a)) {
            return 1;
        }
    }
    return 0;
}

static const char *command(int program, const char *dir)
{
    static char text[9000];
    const char *root = hh_root();
    if (program == 0) {
        snprintf(text, sizeof text, "'%s/build/bin/match' -j 1 -s '%s/src' > '%s/0.txt' 2>&1; echo \"(exit code $?)\" >> '%s/0.txt'; '%s/build/bin/match' -ll -j 1 -s '%s/src' > '%s/notes.txt' 2>&1",
                 root, dir, dir, dir, root, dir, dir);
    } else {
        snprintf(text, sizeof text, "mkdir -p '%s/out'; cp '%s/base/out/statics.json' '%s/out/' 2>/dev/null; HH_JOBS=1 HH_SRC='%s/src' HH_BUILD='%s/out'"
                 " python3 '%s/tools/compare.py' > '%s/1.txt' 2>&1; echo \"(exit code $?)\" >> '%s/1.txt'", dir, work, dir, dir, dir, root, dir, dir);
    }
    return text;
}

static int count(const char *text, const char *what)
{
    int n = 0;
    for (; text && (text = strstr(text, what)); text += strlen(what)) {
        n++;
    }
    return n;
}

// What a program said about a case. Its own words decide: silence is not a verdict.
static int judge(const char *out, const Case *c)      // out: for a note, what match -ll says
{
    char match[600];
    if (!out) {
        return NO_VERDICT;
    }
    if (c->note) {
        const char *line = out, *text = strchr(c->note, ' ');
        char label[40];
        snprintf(label, sizeof label, " %.*s: line ", text ? (int) (text - c->note) : 0, c->note);
        if (!text || strstr(out, "  DIFFERS ") || strstr(out, "  DECLARE ") || !strstr(out, " functions match (") || strstr(out, "not compile")) {
            return NO_VERDICT;
        }
        if (isupper((unsigned char) c->note[0])) {
            return has_line(out, c->note) ? REPORTED : ACCEPTED;
        }
        while ((line = strstr(line, label))) {
            const char *end = strchr(line, '\n'), *at = strstr(line, text + 1);
            if (at && (!end || at < end)) {
                return REPORTED;
            }
            line = end ? end : line + 1;
        }
        return ACCEPTED;
    }
    if (has_line(out, c->want)) {
        return REPORTED;
    }
    if (!strncmp(c->want, "DIFFERS ", 8)) {
        snprintf(match, sizeof match, "MATCH %s", c->want + 8);
        return has_line(out, match) ? ACCEPTED : NO_VERDICT;
    }
    return strstr(out, " functions match (") && !strstr(out, "not compile") ? ACCEPTED : NO_VERDICT;       // no DECLARE line
}

static void show_output(const char *out)
{
    printf("    it said:\n");
    for (const char *line = out ? out : "(nothing: its output is gone)\n"; line && *line;) {
        int n = (int) strcspn(line, "\n");
        printf("      %.*s\n", n, line);
        line += n + (line[n] == '\n');
    }
}

int main(void)
{
    static const char *const program[2] = {"match", "compare.py"};
    int failed = 0, functions = 0, total[3][RESULTS] = {{0}}, ncase[3] = {0};          // what both see or not, notes, for compare.py alone
    char dir[200], path[8700];
    read_cases();
    if (!mkdtemp(work)) {
        die("can't make a folder in /dev/shm");
    }

    // the right answers: every function of tools/test/src must match, and nothing else may be reported
    snprintf(dir, sizeof dir, "%s/base", work);
    mkdir(dir, 0755);
    snprintf(path, sizeof path, "cp -r '%s' '%s/src' && cat '%s'/src/*/*.c > '%s/all.txt'", hh_path("tools/test/src"), dir, dir, dir);
    if (system(path)) {
        die("can't copy tools/test/src");
    }
    snprintf(path, sizeof path, "%s/all.txt", dir);
    functions = count(read_file(path, NULL), "\n{\n");
    for (int p = 0; p < 2; p++) {
        int status = system(command(p, dir));
        snprintf(path, sizeof path, "%s/%d.txt", dir, p);
        const char *out = read_file(path, NULL);
        int right = count(out, "  MATCH "), wrong = count(out, "  DIFFERS ") + count(out, "  UNKNOWN ");
        printf("%-10s %d right answers: %d accepted, %d wrongly rejected, %d no verdict\n", program[p], functions, right, wrong, functions - right - wrong);
        if (status || right != functions || count(out, "  DECLARE ") || count(out, "  VALUE ") || count(out, "  ORDER ") || count(out, "  CONSTANTS ") || count(out, "(exit code 0)") != 1) {
            show_output(out);
            failed++;
        }
        snprintf(path, sizeof path, "%s/notes.txt", dir);
        out = read_file(path, NULL);
        int notes = count(out, ": line ") - count(out, ": something was removed here");      // game_MakeIcon: an empty function
        if (!p && (notes || !out)) {
            printf("%-10s %d notes on right answers\n", program[p], notes);
            show_output(out);
            failed++;
        }
    }

    // the mistakes, a few at a time
    for (int i = 0; i < ncases; i++) {
        const Case *c = &cases[i];
        if (!c->file || !c->want == !c->note || !c->nedits) {
            die("cases.txt: \"%s\" is incomplete", c->name);
        }
        snprintf(path, sizeof path, "tools/test/src/%s", c->file);
        char *text = read_file(hh_path(path), NULL);
        if (!text) {
            die("cases.txt: there is no %s", path);
        }
        for (int k = 0; k < c->nedits; k++) {
            text = replace(text, &c->edit[k], c->name);
        }
        snprintf(path, sizeof path, "%s/%d/src/%s", work, i, c->file);
        make_dirs(path);
        FILE *f = fopen(path, "wb");
        if (!f || fputs(text, f) < 0 || fclose(f)) {
            die("can't write %s", path);
        }
    }
    for (int i = 0, running = 0; i < ncases || running;) {
        if (i < ncases && running < JOBS) {
            if (!fork()) {
                snprintf(dir, sizeof dir, "%s/%d", work, i);
                for (int p = 0; p < 2; p++) {
                    if (system(command(p, dir)) == -1) {
                        _exit(1);
                    }
                }
                _exit(0);
            }
            i++;
            running++;
        } else {
            wait(NULL);
            running--;
        }
    }
    for (int i = 0; i < ncases; i++) {
        for (int p = 0; p < 2; p++) {
            snprintf(path, sizeof path, cases[i].note ? "%s/%d/notes.txt" : "%s/%d/%d.txt", work, i, p);
            const char *out = read_file(path, NULL);
            if ((p && cases[i].note) || (!p && cases[i].gate)) {
                continue;                                    // compare.py has no notes
            }
            int result = judge(out, &cases[i]);
            total[cases[i].note ? 2 : p][result]++;
            ncase[cases[i].note ? 1 : cases[i].gate ? 2 : 0] += !p || cases[i].gate;
            if (result != REPORTED) {
                printf("  %s, %s: %s\n    wanted: %s\n", program[p], result != ACCEPTED ? "NO VERDICT" : cases[i].note ? "NOTHING SAID" : "WRONGLY ACCEPTED",
                       cases[i].name, cases[i].note ? cases[i].note : cases[i].want);
                show_output(out);
                failed++;
            }
        }
    }
    for (int p = 0; p < 2; p++) {
        printf("%-10s %d mistakes: %d reported, %d wrongly accepted, %d no verdict\n", program[p], ncase[0] + p * ncase[2], total[p][REPORTED], total[p][ACCEPTED], total[p][NO_VERDICT]);
    }
    printf("%-10s %d other forms of source: %d reported, %d not noticed, %d no verdict\n", program[0], ncase[1], total[2][REPORTED], total[2][ACCEPTED], total[2][NO_VERDICT]);
    if (access(work, F_OK)) {
        printf("%s was deleted while the test was using it\n", work);
        failed++;
    }
    printf(failed ? "FAILED\n" : "passed\n");
    snprintf(path, sizeof path, "rm -rf -- '%s'", work);
    if (system(path)) {
        printf("can't remove %s\n", work);
    }
    return failed != 0;
}
