# Older releases of the same source

GCC 2.96 removes a test with nothing under it and leaves only its stack. Three older releases, built with an older compiler, still
have such tests, on the same source lines. They show what stood at the missing bytes of 26 functions here. The user has accepted them
(AGENTS.md, R17); `config/older-tests.csv` lists the places, with their lines in 2001. `build/bin/older NAME` shows both releases.

## The releases

All in the folder that tools/near-older.conf names, all with full debug info, all built with an older compiler:

| release | file | date |
|---|---|---|
| Hard Hitter 2 (Japan), "2001" below | SLPS_201.73 | December 2001 |
| Hard Hitter (Japan) | SLPS_200.98 | May 2001 |
| Centre Court - Hard Hitter (Europe) | SLES_506.36 | February 2002 |

- **The old compiler doesn't clean up.** `if (x) { }` leaves its load and a branch to the next instruction. So these releases show
  the tests of which this one only has stack.
- **The source lines are the same.** 22 of the 25 functions have the same length in lines in 2001, and every line that is recorded
  here is recorded there at the same distance from the function's first (AnmStatShot: all but one, explained below). What only
  2001 has on top are jumps over an else, and the statements in the table. All of these stand on lines that are free here.
- **printf in 2001:** 320 lines with a print in functions of equal length. 118 are still prints here, 202 are gone. Both kinds occur in one
  file (cdrom.c 1 and 25, utl.c 3 and 28), so the source had two names for printing.
- `near` reads them: `HH_SIBLINGS=tools/near-older.conf build/bin/near NAME`. Nearly every function counts as "other code" there, so they are
  for reading.

## The older compiler is known, and it judges our source

`ee-gcc2.9-991111-01` with its own assembler, at `-O0 -g -G8`, gives the code of 2001. Compiled with it, most of our functions have the same
instructions as in 2001, apart from nops, offsets and constants (`as2001 all` has the figures). The build without `-01` differs only in nops. It leaves nothing out, so it tells forms apart that this release can't:
`return; } else if` from `return; } if`, a last `break;`, `default: break;`, the order of two arms. `build/bin/as2001` does the comparison. Nops
are left out of the comparison.

## The disabled print was a name defined as nothing

`#define DP` (the real name isn't known), so that `DP("tex(%s)\n", f(x));` becomes `("tex(%s)\n", f(x));`. 40 forms were compiled. What decides
is a print with a call among its arguments, as in UTL_ReleasePreLoadTex: the original keeps the call, has no string, and has **no
line record** for the statement.

| form | call kept | string gone | no line record |
|---|---|---|---|
| `#define DP` | yes | yes | **yes** |
| `(void)`, `(args)`, `do { args; } while (0)`, `(args, 0)`: 22 forms in all that evaluate the arguments | yes | yes | no |
| `if (0) printf`, `while (0) printf`, `0 && printf`, `if (1) ; else printf` | no | no with `if` and `while` | yes |
| a macro with arguments and an empty body, `1 ? 0 : printf`, `sizeof` | no | yes | yes |

Tested on finished functions: with their leftover calls put back into such a print, UTL_ReleasePreLoadTex and game_DispMemInfo have the
statement starts of the original exactly. As they are now, they have one or two too many. UTL_MemAlloc and PANM_DispDebugInfo keep
only differences of layout (several statements on one line).

- **An argument that stays has no line of its own.** It counts as part of the statement before. That is the "often on the line of the
  statement before" of docs/idioms.md.
- **Exception, not explained:** in mem_DispMemInfoInError (mem.c) the calls among the arguments are gone, too. mem.c was rewritten
  after 2001, so it may have had another form of the macro. The macro isn't proven for that file.
- The string that is left without a reader in game_mc.c ("スロット %d\n") is another case: a real printf behind a `break;`.

## The functions

"Window": the bytes that fit, measured with 1 to 17 tests of 4 bytes at that place. Without the older releases every test of such a size fits, so
the number of equal forms has no limit; with them there is one. "exact": only that size fits, so the older statement also passes a check.
Lines are those of this release; the comments in src/ and the list have those of 2001, which can differ by a constant.

| function | window | the statement of the older release | lines free here |
|---|---|---|---|
| Cdrom_Fopen | 4-16 | 849 `if (err) printf("retry:%d.\n", err);` | 848-850 |
| Cdrom_IsLoadFileEnd | 12-24 | 595 `if (*loading_adr == 0x99) { printf("noting...\n"); }` | 595-597 |
| UTL_ChangeTexPtr | 4, exact | 1755 `if (!new_tex) { printf("---------- Tex '%s' Remove!! ...", old_name); }` | 1755-1757 |
| UTL_ReleasePreLoadTexOne | 24-36 | 1271 `if (utl_tex[i]->refCount >= 2) { printf("tex(%s) refCount = %d\n", ...); }` | 1271-1273 |
| ai_BsRecordScoreDisp, ai_BsDbls..., ai_Rt..., ai_RtDbls... | over 4 | `} else if (situation & 0x80) {` "深い", and spin type 0 as an arm: "フラット" | same |
| game_CalcAllinView | 8-20 | 352 `} else if (calg->alg_no == 11) { }` (empty in 2001, too) | 352-354 |
| game_DbgProc | 16-28 | 3777 `if (IPT_dbg_pad2->btn_e & 0x100) { }` (empty in all three) | 3777-3785 |
| game_DrwReleaseCharaTex | 4-16 | four times `if (UTL_ReleasePreLoadTexOne(str) < 0) { printf("wear tex release err(%s)\n", str); }` | 2 behind each |
| game_MtMain | 32, exact | 3151 `} else if (IPT_menu_pad->btn_e & 0x10) { }` (empty in 2001; there the button is 0x40, as at 15 other places) | 3151-3156 |
| sound_DriveVagQue | 32, exact | 286 `if (sound_vag.que[command][0].no >= 0) { printf("sound_vag > ! ! ! ERROR ..."); }` | 286-288 |
| game_RecordReplayAnim | 4 and 12, exact | 223 `if (!skinanimdata) { }` (empty); 298 `if (game->rally_time == 1) { printf("rally time is 1!!\n"); }` | 223-225, 298-302 |
| game_PrepareRplyEvent | 4, exact | 721 `if (tmp_ev.end == 0) { printf("???\n"); }` | 721-723 |
| game_AnmStatShot | 4, exact | 3710 `if (game_AnimCheckSwingTime(game, plyr_no)) { }` (empty) | 3711-3712 |
| game_CheckGood | 4, exact | 1999 `if (index <= 0) printf("--- 3\n");` | 1999 |
| game_SetShotAnim | 4, exact, and over 4 | 2226, 2321, 2337: the same with "--- 6", "--- 10", "--- 11" | same |
| game_CheckSmash | 8-20 | 1903 the same with "--- 1"; 1951 `if (!panm->shot.pass_by_lob) { }` (empty) | 1903, 1951-1954 |
| game_AnmCheckCrash | 4-16 | 2055 the same with "--- 12" | 2055 |
| game_DrwBoy1 | 8-20 | 773 `if (!(game->pause_mode & 1)) { }` (empty) | 773-776 |
| game_MemCardMain | 8, exact | 1039 `} else if (m == 4) { }` (empty) | 1039-1042 |
| game_ChkLock | 4-16 | 2238 `if (plyr->no == 0) { printf("/// direct = %d / dx = %7.3f\n", direct, dx); }` | 2238-2240 |
| game_PauseMenuExec | 48-60 | 3658 `} else if (IPT_pad[game->pause_pad_no].btn_r & 0x4000) { }` (empty in all three) | 3658-3664 |
| Mem_DispInfo | 4-16 | 1143 `} else if (sum > 0) {` and two prints | 1143-1146 |

- **How strong:** the first 22 rest on functions that are the same line for line. **game_ChkLock** is one line longer here, in the middle, and
  agrees on both sides of it. **game_PauseMenuExec** has 99 lines here and 53 to 66 there, so only its end can be compared; there the size (60 bytes)
  is the check. **Mem_DispInfo** is the weakest: its older form is MEM_DispInfo, with other data and the same end.
- **A check that nobody chose:** game_SetShotAnim matches only with 6, 10 and 11 together. 6 alone, 6 and 9, 6 and 10, 6 and 11 don't, nor does
  it without 6. game_RecordReplayAnim matches only with both.
- **What stays open in all of them:** the bytes confirm the size of a test and nothing else. That a test wasn't changed between December 2001 and August 2002,
  say from `<= 0` to `< 0`, can't be shown.
- **In the ...RecordScoreDisp functions** the braces held a statement: with something in them (`DP("x");` or `;`) `match` has no structure note left, with
  empty braces three. That is evidence from this release.

### Settled by compiling, so that nobody tries it again

- **Cdrom_Fopen:** the two outer loops are `do`; `while (1)` with `continue` and `break` gives other jumps.
- **UTL_ReleasePreLoadTexOne:** the loop at the end is `while (!utl_tex[i]) { if (--i < 0) { break; } }` by its lines; `do { } while (--i >= 0)` has the same bytes.
- **UTL_ChangeTexPtr:** no way to write the MAX of line 1765 gives the 4 bytes.
- **game_CalcAllinView:** the ranges are `!(x >= -a && x <= a)`, and the sign goes through a pointer (`END_SIGN(&game->plyr[i])`).
- **game_AnmStatShot:** `if (swing_time - 2.0f > to_hit_time) { } else if` could be `if (!(...))` by this release's code. In 2001 the jump
  over the else stands on the line of the `} else if` (3760), so the empty arm is the original's. The same holds for spin type 0 in the
  four ...RecordScoreDisp functions, and for `dist <= k` in game_ChkLock.
- **game_ChkLock:** each test of the chain (2206 to 2216) has a line of its own, so it isn't one condition. `goto lock;` five times gives the same bytes.
- **game_PrepareRplyEvent, game_RecordReplayAnim:** other forms of the conditions, of `% 720` and of the MIN give other code or the same stack.
- **game_CaptureToRaster:** s32, d64, x and y are `register`: the debug info lists them before img. or_data isn't in this release's debug info: a
  register variable with a constant value leaves no record. The name is that of 2001. As a constant in the operand it is loaded first, and 13 of 108
  instructions differ.
- **game_MemCardMain:** in 2001, lines 761 to 790 are the choice of the slot, with left, right and the print "スロット %d\n". They stand behind a
  `break;` in both releases; see "Places that this release has a sign of".
- **sound_DriveVagQue:** the European Go Go Golf (SLES-51055, August 2002) has the test and its print, too.

## game_ManipulateDbgLight: the same question

In 2001 its first statement is `return;`, and some 60 lines that can't be reached follow, with six locals in a nested block. The old compiler kept
the code. Here only their stack is left: 16 + 16 + 16 + 16 + 64 + 16 = 144 bytes, the whole difference. No `if` is empty.

- The frame is specific: without p8, without rv, or with one more vector it differs. With the six at the function's top the bytes are the same, but then the
  debug info would list them, and it lists only the parameter. `if (0)` in place of `return;` gives the same bytes; 2001 has a plain jump.
- 69 lines in both releases. The compiled version has the original's two line records and its mark on the function's own block.
- **Not proven:** that the statements behind the return are still those of 2001. The source says so. `rules` has six advisories (R7, locals
  that the debug info doesn't have) and no [match] finding.

## The finished functions against 2001

All of them were compared, in three lanes, with `older` and `as2001` (December 2026). `as2001 all` went from 1,308 functions with the same instructions to 1,584; 18
differ in jumps only and 258 in more. What was wrong in src/ and gave the same bytes here: an else written as code behind a `return;` (126 algorithms
in ai/ alone), last `break;`s and `default:`s, `while (1) { }` for `for (;;) { }`, macros without their `do { } while (0)`, the order of sums, `--` for
`-= 1`. docs/idioms.md has the forms that only the older compiler tells apart.

What is left, all of it looked at:

- **Prints that only 2001 has,** and code for them.
- **The game was changed:** new constants, sounds, languages, names (Mem_ for MEM_). mem.c was rewritten: only names, ends and
  mem_DynSizeReduce were compared.
- **RwMatrix was aligned to 8 bytes in 2001** and isn't here (`ld`/`sd` against `ldl`/`ldr`): another version of RenderWare's headers. Probably
  the same for the structures in mcmain.c.
- **One register or operand the other way round,** where no spelling gave 2001's: PANM_GetAnimName, PLYR_SetConcentrationSkill, game_WtSetCpuLevel.
- The places under "What only 2001 shows".

An else and a `return;` at the end of a function without a result can't be told apart in 2001 either, and `else if` and `continue;` in game_MnuCharaSlct
(928, 1048) can't in any release.

## Places that this release has a sign of

20 places in 16 functions, accepted by the user (AGENTS.md, R17). 2001 shows them, and this release has a trace of the code, or the test itself. No byte of a function
depends on them. `config/older-tests.csv` lists them, and `older check` confirms every line.

**Code that can't be reached, behind a `return;` or `break;` that both releases have.** as2001 gives the code of 2001 for all of it, but for one print of game_MakeIcon.

| function | what it did | the trace in this release |
|---|---|---|
| game_MakeIcon | wrote the model of the memory card icon | all its texts (0x354960 to 0x354A90) and the lines of its six loops |
| game_WinkExec, game_WinkTerm | let a man wink | "tex not found." (0x354590), which both use |
| game_MemCardMain, FOCUS_SELECT_SLOT | the choice of the slot | "スロット %d\n" (0x354C00) |
| game_SndPlaySpike | the squeaking of the shoes | the line of its loop's head, 539 |
| MemCardSystemTerm, `case 10` | looked for a card of the first PlayStation | the line of its loop's head, 1328 |

**The constants prove the first three rows,** of the wink functions at least one. Each file's .rodata was looked for in the original as a whole, without the words that
have a relocation. All files of the game stand there, one behind the other, without a word that differs. Without this code, game_drw.c differed in 11 words and
game_mc.c in 47, and game_lcl.c was 322 bytes too short. `compare.py` checks this (`CONSTANTS`). What the texts don't show is the rest of the statements:
that they are still those of 2001 is a guess.

**An arm with nothing in it.** This release has the test. The opposite test, or a `break;` in the arm, gives the same instructions; 2001 has the arm.

| function | line here | in 2001 |
|---|---|---|
| game_CpuExec | 2567, 2570 | two prints: the swing has begun already; locked already and the ball is behind |
| game_GetAnimStatus | 3986, 3992 | empty |
| game_AnimExec | 4760 | empty |
| game_CalcAllinView | 330, 334 | empty |
| game_LoadCourt | 745 | empty |
| game_MainPhysical | 3293 | empty |
| game_MnuOption | 502 | empty |
| PANM_SetRotation | 414 | empty; the lines of this release have no room for the opposite test around a second `if` |
| game_ReplayAnim | 396 | an empty else, with a line of its own in this release, too |
| game_AnimCheckMakeShiftMove | 1050 | the same |

## What only 2001 shows

Nothing in this release shows these: the bytes, the lines and the texts are the same without them. So src/ leaves them out, and a comment says so where it helps to
understand the code. Most were compiled with both compilers; game_LockAdjust and game_SetTgtPos weren't. Lines are those of this release, or of 2001 where marked.

- **An empty else:** Ai_Exec (970; in May 2001 it called ai_SetNextAlgType), game_PhaseInGame (1896), game_MainPhysical (3348), game_DrwBoy1 (737), game_CheckStayShot (700),
  game_CheckSmash (1926), game_AnmIndexMove (2856), game_AnmIndexLock (3162), game_AnmStatShot (3832, 3835), game_AdjustHitPos (1276, or a `return;`), mem_DynSizeReduce
  (2001: 671), MemCardSystemTerm (2001: 1112), utl_ChangeBspTexFliterCB (2001: 908, or a `continue;`). With a print: Cdrom_IsLoadFileEnd (2001: 601, 604),
  CALG_MoveLinearFromNowWatch (237), game_NrtPlay (1653).
- **An empty if:** game_GetAnimIndex (4157), MrpKwanWinDestroy (2001: 309), videoCallback (2001: 86). With a print: game_CdFopen (4633), game_DrwTermDispBall (3013),
  DSOUND_DebugMenuStream (2001: 585), DSOUND_DebugMenuVag (2001: 632), main_ExitAll (2001: 178).
- **Code that can't be reached:** the four doubles NetDash algorithms of ai/, game_AnmStatMove (3530), game_AnmCheckMoveEnablePos and ...PosWall (3328, 3363), game_DrwHead
  (404), game_SetEmotionCalg (811), game_SetHitEffectTsk (1551), game_ControlNameSprite (1306), six of game_CalgReplay1 to 7 (`if (0) { return; }`),
  MAIN_GetMinIOPFreeMem (2001: 457), game_LockAdjust (2253), game_SetTgtPos (579 to 631), which aimed at fixed places.
- **A jump or return that can't be reached:** ai_GetDblsOppSafetySideSgn (396), ai_ChkMovePriority (676), five of the ai_AlgMv functions, SkinAnimLoad (73), game_IsMaleFaceChara,
  game_SetDispPointTsk, game_ShootingExec, MemCardSystemTerm (six), audioDecSendToIOP, utl_GetTim2Format, utl_GetTim2Bpp.

## Not checked

- The two golf games. The European one (August 2002) has sound_DriveVagQue with its print, from a newer compiler.
- May 2001 and Centre Court were read for prints and for ai/ only.
- `as2001` leaves out constants and offsets. Whether a constant changed can only be seen in `older`.
