# Project profile

Source rules: the `decomp-code-rules` skill. This file fills in its project profile.

- **Compiler and dialect:** Sony EE GCC 2.96, C (gnu89): declarations at the top of a block; `//` comments are accepted.
  `long` is 64 bits, pointers and `int` are 32. See README.md for the exact versions and flags.
- **Compiler decisions (the user, 2026-12-22 and 23):** two workarounds in `config/toolchain.json` stand in for a 2.96
  release that isn't available: `"floats": "nearest"` (the original rounds float constants; ours cuts them off) and
  `"loops": "9"` (the original pads very short loops to 9 instructions; ours to 7). Don't look for another compiler, and
  don't work around either in the source: write the plain decimal (`0.1f`) and the plain loop. Compile only through
  `tools/build.py`, `tools/compare.py` or `match`; calling `ee-gcc` directly gives wrong code. If some other difference
  points to the compiler, report it with the instructions as evidence.
- **Initial values of globals (the user, 2026-12-23):** the build has `-fno-common`, as the original did: its zero globals stand in
  .data and .sdata. Give a non-static global `= 0`, `= NULL` or `{ 0 }` only if the original did. Its debug record then stands before the
  file's first function; without a value it stands behind the last one, and the variable behind the file's strings.
- **Annotation format:** none for matched functions. There are no stubs: a function not written yet is simply absent.
  Don't leave a non-matching function in `src/`; `compare.py` fails on it.
- **Naming style:** recorded. Every function, parameter, local, global, struct and member name is in the debug info and is
  kept verbatim, odd spellings included. No placeholder names are ever needed. Constants have no recorded names:
  leave the number unless an enum in `types.h` covers it, or it has a well-known name (next entry). docs/numbers.md says what they mean.
  Exception (the user, 2026-12-23): the 52 steps of the memory card, `mc.focus`, have the names that the game's own table of texts
  gives them (FOCUS_INIT and so on). The enum is in `include/library.h`.
- **Known names and our own macros (the user, 2026-12-23):**
  - Hardware registers may have the names of Sony's manuals, RenderWare's macros their public names, and the constants of a
    published algorithm their published names. Say in a comment where the names come from. src/timer/timer.c and
    src/rnd/rnd2.c show it. The game's own numbers stay numbers.
  - An expression that repeats so often that the original surely had a macro may get one in `include/library.h`, marked as
    our name. Use it only where compiling confirms it. Don't define such a macro in a source file: propose it in your report.
- **Layout style:** four spaces, function brace on its own line, other braces on the same line, always braced. id-style
  function banner. The original's layout is unknown; this is a choice.
- **Evidence sources:** the debug info in SLUS_205.68 (`tools/show.py`), the sibling releases named in README.md, and
  three older releases of the same source (docs/older-releases.md). `build/bin/older NAME` puts the release of December 2001 next to
  this one, line by line. Its compiler kept tests, jumps and prints that ours removed. "2001" always means that release, SLPS-20173.
  `build/bin/as2001 NAME` compiles our source with that compiler and compares it with 2001: a jump too many or too few there is a wrong
  structure of ours (`else`, `break;`, `default:`, early `return`), unless the source changed since. This release decides.
- **Line information:** `.mdebug` records line data, but only code and referents are compared, so layout is free.
- **Commands:** (C tools: put `wsl.exe -e` in front) first draft `build/bin/draft NAME`; per-function check
  `build/bin/match NAME`; twins `build/bin/near NAME`; rules `build/bin/rules` (exit code 0); gate `python tools/compare.py`
  (exit code 0); types `python tools/build.py --types`; original lines and locals `python tools/show.py NAME`.
- **A call without a prototype:** where the original had none in scope, give the header's one another name around the include
  (`#define F F_with_prototype`, include, `#undef F`), with a `RULE-EXCEPTION: R25` and the evidence. src/lgt/lgt.c shows it.
  Do this only where the instructions differ. Where only the line records show the missing prototype, use the header's.
- **Start from the draft** (`build/bin/draft NAME`), not from nothing. `docs/idioms.md` says which C gives which instructions.
- **Tooling language:** write new tools in C (built with the host `gcc` in WSL). Avoid Python for new tools; the existing
  Python scripts stay.
- **Rule changes:**
  - R1/R2: `include/types.h`, `functions.h` and `globals.h` are generated. Change `tools/extract.py`, not the files.
  - R17: an unused local is allowed when `show.py` lists it; say so in a comment.
  - R17: an odd statement is the original's own only when the original's code shows it. The checker tests that for an `if`
    with nothing under it and for a member set to itself. A comment never excuses one.
  - R17, empty `if` (the user, 2026-12-23): where the original's instructions show the test, an empty `if` is genuine and
    the function counts. Write `// nothing under this test in the release` in the braces. Don't invent the removed message
    or a macro for it. Without that proof (only stack space is left, for example) the function stays MATCH-PENDING, unless the next
    entry covers it.
  - R17, tests that only 2001 shows (the user, 2026-12-23): an empty `if`, an empty `else` or code behind a `return;` of which this
    release has nothing but stack is genuine at 39 of the places in `config/older-tests.csv`, in 26 functions. The comment names the
    line: `// nothing under this test in the release; 2001, line 1998: "--- 3\n"`, with the print that stood there, or `the same`.
    `rules` accepts these places only, and only while the function matches; `older check` compares the list with 2001. The bytes prove
    the size of such a test, not its wording. The column `weaker` says where less of the function can be compared. A new place needs
    the user's ruling: report it with its line.
  - R17, places of 2001 that this release has a sign of (the user, 2026-12-23): the other 20 places in that list, in 16 functions, are genuine, too. Six are code behind a
    `return;` or `break;` whose texts or loop lines are still in this release; the rest are empty arms of a test that this release has, or whose `else` has a line of its own.
    docs/older-releases.md has the evidence for each. Where 2001 has more and this release has no sign of it, src/ leaves it out
    (the same file, "What only 2001 shows").
  - R17: a `volatile` global or member needs a `// volatile: <evidence>` note. A volatile local is never allowed.
  - R18, single instructions that C can't give (`sync.l`, `ei`): allowed where the original has them, through a macro of
    include/library.h where Sony had one (`ExitHandler()`). The checker lists them as advisory. So far:
    IntGsStoreImageHandler (utl/utl_si.c). A function written in assembly as a whole is reported, not matched.
  - R18, a block of assembly in a C function (the user, 2026-12-23): allowed only where the original has instructions that C can't
    give, and only for the stretch that has them. There is one: the inner loop of game_CaptureToRaster (game/game_drw.c), 20 of whose
    29 instructions are multimedia ones. The checker lists it as advisory.
