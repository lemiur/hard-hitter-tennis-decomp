// as2001.c -- our source, compiled with the older compiler, next to the code of the release of December 2001
//
//   as2001 NAME...          where the two differ
//   as2001 FILE.c ...       one line for each function of these files that differs. With the folder: game/game_anm.c
//   as2001 all              the functions that differ in jumps only, and the sums
//
// Options: -s DIR takes another source folder. NAME=OTHER when the function has another name in 2001.
//
// The older compiler leaves nothing out: every test, `break;` and else has its instructions. Where the source hasn't changed
// since 2001, ours must give the code of 2001, so a jump too many or too few is a wrong structure in our source that this
// release's bytes can't show. Where the source has changed, this release decides (docs/older-releases.md).
//
// Left out: the nops, which another assembler sets differently, offsets and constants (structures have changed), and how a
// small variable is reached. "goes to" means that the same jump goes to different places: our `break;` leaves the switch, for
// example, where 2001 goes to the end of an if/else chain, past an empty arm.

#include "near_game.h"
#include "match_dis.h"
#include <sys/wait.h>

typedef struct {
    uint32_t key;
    int at;                                                  // which instruction of the function
} Step;

typedef struct {
    uint32_t addr, size;
    const uint32_t *word;
    const char **symbol;                                     // ours: what a call goes to
    const DebugFunc *debug;
    Step *step;
    int n;
} Code;

typedef struct {
    char *path;
    Elf elf;
    Debug debug;
    uint8_t *type;                                           // for each word of .text its relocation, or 0
    const char **symbol;
    int text;
} Object;

enum { JUMP = 0x10000000 };

static Game game, then;
static char out[] = "/tmp/hh-as2001.XXXXXX";

static uint32_t name_key(const char *s)
{
    uint32_t h = 2166136261u;
    while (s && *s) {
        h = (h ^ (uint8_t) *s++) * 16777619u;
    }
    return 0x0C000000u | (h & 0x3FFFFFF);
}

// What must be the same. `call` is the name of the function that a jal goes to.
static uint32_t key_of(uint32_t w, const char *call)
{
    uint32_t op = OP(w), rs = RS(w), rt = RT(w);
    if (op == OP_J || op == OP_JAL) {
        return name_key(call);
    }
    if (w >> 16 == 0x1000) {
        return JUMP;
    }
    if (any_branch(w)) {
        return w & 0xFFFF0000;
    }
    if (op == 0 && (FN(w) == 0x21 || FN(w) == 0x25) && !rt) {
        return (w & ~63u) | 0x2D;                            // a move, in three spellings
    }
    if (is_memory(w) && rs == 1) {
        rs = REG_GP;                                         // through $at: a variable that isn't small there
    }
    if (is_memory(w)) {
        return op << 26 | rs << 21 | rt << 16;
    }
    if (op == 13 || op == OP_ADDIU || op == OP_LUI) {        // a constant or an address, in any spelling
        return (uint32_t) OP_ADDIU << 26 | rt << 16;
    }
    return op >= 8 && op < 16 ? w & 0xFFFF0000 : w;
}

static void make_steps(Code *c, const Game *names)
{
    int n = (int) c->size / 4;
    c->step = xalloc((size_t) (n + 1) * sizeof *c->step);
    for (int i = 0; i < n; i++) {
        uint32_t w = c->word[i];
        const char *call = c->symbol ? c->symbol[i] : NULL;
        if (!w || (OP(w) == OP_LUI && RT(w) == 1)) {
            continue;
        }
        if (names && (OP(w) == OP_JAL || OP(w) == OP_J)) {
            const ElfSymbol *s = elf_symbol_at(&names->elf, (c->addr & 0xF0000000) | (w & 0x3FFFFFF) << 2);
            call = s ? s->name : NULL;
        }
        uint32_t key = key_of(w, call);
        int k = c->n;
        if (k && key >> 26 == OP_ADDIU && c->step[k - 1].key == key) {
            continue;                                        // the second half of an address or a long constant
        }
        c->step[c->n++] = (Step) {key, i};
    }
}

static int code_line(const Code *c, int i)
{
    int line = 0;
    for (int k = 0; c->debug && k < c->debug->nline && c->debug->line[k].addr <= c->debug->addr + 4 * (uint32_t) i; k++) {
        line = c->debug->line[k].line;
    }
    return line;
}

static void print_steps(const Code *c, int from, int to)
{
    int shown = 0;
    for (int i = from; i < to; i++) {
        uint32_t w = c->word[c->step[i].at];
        char s[100];
        if (shown++ == 7) {
            printf(" ... (%d more)", to - i);
            break;
        }
        printf("%s", i > from ? " | " : "");
        if (OP(w) == OP_JAL) {
            const ElfSymbol *f = c->symbol ? NULL : elf_symbol_at(&then.elf, (c->addr & 0xF0000000) | (w & 0x3FFFFFF) << 2);
            const char *name = c->symbol ? c->symbol[c->step[i].at] : f ? f->name : NULL;
            printf("%s()", name ? name : "?");
        } else if (any_branch(w)) {
            int to_line = code_line(c, c->step[i].at + 1 + IMM(w));
            printf("%s to %d", c->step[i].key == JUMP ? "jump" : "test", to_line);
        } else {
            dis(w, s, sizeof s);
            char *at = strchr(s, '@');
            if (at) {
                char rest[100];
                snprintf(rest, sizeof rest, "%s", at + 1);
                snprintf(at, sizeof s - (size_t) (at - s), "%d%s", OP(w) == OP_LUI ? (int) (w & 0xFFFF) : IMM(w), rest);
            }
            for (char *p = strstr(s, "  "); p; p = strstr(s, "  ")) {
                memmove(p, p + 1, strlen(p));
            }
            printf("%s", s);
        }
    }
}

typedef struct {
    int hunks, jumps, more, fewer;                           // jumps: hunks of nothing but plain jumps; ours has more or fewer
    int targets;                                             // the same branch to different places
} Result;

static int first_step(const Code *c, int at)                 // the first step at or behind an instruction
{
    int i = 0;
    while (i < c->n && c->step[i].at < at) {
        i++;
    }
    return i;
}

// Do the branches that go together go to places that go together? pair: the step of b for each of a, or -1.
static int compare_targets(const Code *a, const Code *b, const int *pair, int print)
{
    int n = 0;
    for (int i = 0; i < a->n; i++) {
        uint32_t w = a->word[a->step[i].at];
        if (pair[i] < 0 || !any_branch(w)) {
            continue;
        }
        int at = b->step[pair[i]].at, to = a->step[i].at + 1 + IMM(w), to2 = at + 1 + IMM(b->word[at]);
        int step = first_step(a, to);
        if (pair[step] >= 0 && pair[step] != first_step(b, to2)) {
            n++;
            if (print) {
                printf("  line %d, 2001 line %d: ours goes to %d, 2001 to %d\n", code_line(a, a->step[i].at), code_line(b, at), code_line(a, to), code_line(b, to2));
            }
        }
    }
    return n;
}

static Result compare_code(const Code *a, const Code *b, int print)
{
    Result r = {0};
    int w = b->n + 1;
    uint16_t *best = xalloc((size_t) (a->n + 1) * (size_t) w * sizeof *best);
    for (int i = a->n - 1; i >= 0; i--) {
        for (int k = b->n - 1; k >= 0; k--) {
            best[i * w + k] = a->step[i].key == b->step[k].key ? (uint16_t) (best[(i + 1) * w + k + 1] + 1)
                : best[(i + 1) * w + k] >= best[i * w + k + 1] ? best[(i + 1) * w + k] : best[i * w + k + 1];
        }
    }
    int *pair = xalloc((size_t) (a->n + 1) * sizeof *pair);
    for (int i = 0; i < a->n; i++) {
        pair[i] = -1;
    }
    pair[a->n] = b->n;
    for (int i = 0, k = 0; i < a->n || k < b->n;) {
        if (i < a->n && k < b->n && a->step[i].key == b->step[k].key) {
            pair[i] = k;
            i++;
            k++;
            continue;
        }
        int i0 = i, k0 = k, only_jumps = 1;
        while ((i < a->n || k < b->n) && !(i < a->n && k < b->n && a->step[i].key == b->step[k].key)) {
            if (k == b->n || (i < a->n && best[(i + 1) * w + k] >= best[i * w + k + 1])) {
                only_jumps &= a->step[i++].key == JUMP;
            } else {
                only_jumps &= b->step[k++].key == JUMP;
            }
        }
        r.hunks++;
        r.jumps += only_jumps;
        r.more += only_jumps ? i - i0 : 0;
        r.fewer += only_jumps ? k - k0 : 0;
        if (print) {
            int at = i0 < i ? a->step[i0].at : i0 ? a->step[i0 - 1].at : 0, there = k0 < k ? b->step[k0].at : k0 ? b->step[k0 - 1].at : 0;
            printf("  %s%d, 2001 line %d%s: ", i0 < i ? "line " : "behind line ", code_line(a, at), code_line(b, there), only_jumps ? ", jumps" : "");
            if (i0 < i) {
                printf("only ours: ");
                print_steps(a, i0, i);
            }
            if (k0 < k) {
                printf("%sonly 2001: ", i0 < i ? "\n      " : "");
                print_steps(b, k0, k);
            }
            printf("\n");
        }
    }
    r.targets = compare_targets(a, b, pair, print);
    free(pair);
    free(best);
    return r;
}

// ---------------------------------------------------------------- the objects

static Object *open_object(const char *file)
{
    static Object *list;
    static int n;
    for (int i = 0; i < n; i++) {
        if (!strcmp(list[i].path, file)) {
            return list[i].text >= 0 ? &list[i] : NULL;
        }
    }
    GROW(list, n);
    Object *o = &list[n++];
    memset(o, 0, sizeof *o);
    o->path = strdup(file);
    o->text = -1;
    if (!elf_open(&o->elf, keepf("%s/src/%.*s.o", out, (int) strlen(file) - 2, file)) || !debug_load(&o->debug, &o->elf)) {
        return NULL;
    }
    const Elf *e = &o->elf;
    for (int i = 0; i < e->nsections; i++) {
        o->text = !strcmp(e->sections[i].name, ".text") ? i : o->text;
    }
    size_t words = e->sections[o->text].size / 4;
    o->symbol = xalloc((words + 1) * sizeof *o->symbol);
    for (int i = 0; i < e->nsections; i++) {
        const ElfSection *s = &e->sections[i];
        if (s->type == 9 && (int) s->info == o->text) {
            for (uint32_t k = 0; k + 8 <= s->size; k += 8) {
                uint32_t at = get32(e->data + s->offset + k), info = get32(e->data + s->offset + k + 4);
                if ((info & 255) == 4 && at / 4 < words) {   // R_MIPS_26: a call
                    const ElfSymbol *sym = &e->symbols[info >> 8];
                    if (sym->type == ELF_SECTION) {          // to a static function: the word has its offset
                        uint32_t to = (get32(e->data + e->sections[o->text].offset + at) & 0x3FFFFFF) << 2;
                        for (int m = 0; m < e->nsymbols; m++) {
                            if (e->symbols[m].type == ELF_FUNC && e->symbols[m].section == o->text && e->symbols[m].addr == to) {
                                sym = &e->symbols[m];
                            }
                        }
                    }
                    o->symbol[at / 4] = sym->name;
                }
            }
        }
    }
    return o;
}

static int ours(const Func *f, Code *c)
{
    Object *o = open_object(f->file);
    for (int i = 0; o && i < o->elf.nsymbols; i++) {
        const ElfSymbol *s = &o->elf.symbols[i];
        if (s->type == ELF_FUNC && s->section == o->text && !strcmp(s->name, f->name)) {
            *c = (Code) {.addr = s->addr, .size = s->size, .word = (const uint32_t *) (const void *) (o->elf.data + o->elf.sections[o->text].offset + s->addr), .symbol = o->symbol + s->addr / 4};
            for (int k = 0; k < o->debug.nfunc; k++) {
                c->debug = !strcmp(o->debug.func[k].name, f->name) ? &o->debug.func[k] : c->debug;
            }
            make_steps(c, NULL);
            return 1;
        }
    }
    return 0;
}

static int theirs(const Func *f, const char *name, Code *c)
{
    const Func *o = find(&then, name, f->file);
    if (!o || !elf_at(&then.elf, o->addr, o->size)) {
        return 0;
    }
    *c = (Code) {.addr = o->addr, .size = o->size, .word = (const uint32_t *) (const void *) elf_at(&then.elf, o->addr, o->size), .debug = o->debug};
    make_steps(c, &then);
    return 1;
}

static void check_file(const char *file, int details, int sum[4])
{
    for (int i = 0; i < game.nfunc; i++) {
        const Func *f = &game.func[i];
        Code a = {0}, b = {0};
        if (strcmp(f->file, file) || !ours(f, &a) || !theirs(f, f->name, &b)) {
            continue;
        }
        Result r = compare_code(&a, &b, 0);
        int kind = !r.hunks && !r.targets ? 0 : r.hunks == r.jumps ? 1 : 2;
        sum[kind]++;
        if (details ? kind : kind == 1) {
            printf("  %-34s ", f->name);
            if (kind == 2) {
                printf("%d places differ, ", r.hunks);
            }
            printf("%d in jumps only (%d too many, %d missing)", r.jumps, r.more, r.fewer);
            printf(r.targets ? ", %d go to another place\n" : "\n", r.targets);
        }
        free(a.step);
        free(b.step);
    }
}

static int run(int argc, char **argv)
{
    const char *src = "src";
    int nword = 0, sum[4] = {0};
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "-s") && i + 1 < argc) {
            src = argv[++i];
        } else {
            argv[++nword] = argv[i];
        }
    }
    if (chdir(hh_root()) || system(keepf("bash tools/as2001.sh '%s' %s", src, out))) {
        return 2;
    }
    for (int i = 1; i <= nword; i++) {
        size_t n = strlen(argv[i]);
        if (!strcmp(argv[i], "all")) {
            for (int k = 0; k < game.nfunc; k++) {
                if (!k || strcmp(game.func[k].file, game.func[k - 1].file)) {
                    int one[4] = {0};
                    check_file(game.func[k].file, 0, one);
                    printf("%-22s %3d the same, %3d differ in jumps only, %3d differ\n", game.func[k].file, one[0], one[1], one[2]);
                    for (int m = 0; m < 3; m++) {
                        sum[m] += one[m];
                    }
                }
            }
            printf("%d functions the same, %d differ in jumps only, %d differ\n", sum[0], sum[1], sum[2]);
        } else if (n > 2 && !strcmp(argv[i] + n - 2, ".c")) {
            int one[4] = {0};
            check_file(argv[i], 1, one);
            printf("%-22s %3d the same, %3d differ in jumps only, %3d differ\n", argv[i], one[0], one[1], one[2]);
        } else {
            char *eq = strchr(argv[i], '=');
            Code a = {0}, b = {0};
            if (eq) {
                *eq = 0;
            }
            const Func *f = find(&game, argv[i], NULL);
            if (!f || !ours(f, &a) || !theirs(f, eq ? eq + 1 : f->name, &b)) {
                printf("%s: not in both\n", argv[i]);
                continue;
            }
            printf("%s  %s\n", f->file, f->name);
            Result r = compare_code(&a, &b, 1);
            printf("  %d places differ, %d of them in jumps only; %d jumps go to another place\n", r.hunks, r.jumps, r.targets);
        }
    }
    return 0;
}

int main(int argc, char **argv)
{
    if (argc < 2 || (argv[1][0] == '-' && strcmp(argv[1], "-s"))) {
        printf("as2001 [-s DIR] NAME... | FILE.c... | all\n");
        return 2;
    }
    if (!load_game(&game, "Hard Hitter Tennis", hh_path("orig/SLUS_205.68"), 0)) {
        die("%s", elf_error);
    }
    load_siblings("tools/near-older.conf");
    if (!nsibling) {
        die("the release of 2001 isn't there: see tools/near-older.conf");
    }
    then = sibling[0];
    if (!mkdtemp(out)) {
        die("can't make a folder in /tmp");
    }
    int status = run(argc, argv);
    if (!strncmp(out, "/tmp/hh-as2001.", 15) && system(keepf("rm -r %s", out))) {
        return 2;
    }
    return status;
}
