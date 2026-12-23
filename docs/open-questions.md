# Open questions in finished functions

What the bytes don't settle. The functions match; add an answer here or in the source when there is evidence.

- **Macros of our own.** RANDOM, DEG2RAD, RAD2DEG and SIGN in library.h have names of ours. Several places negate the finished
  product of RAD2DEG. The bytes can't tell `DEG2RAD(x)` from the expression written out.
- **cam/cam.c:** the fog distance is 5.0 in CAM_InitMdul and 50.0 in CAM_Init. 5.85 is 4.5 * 1.3, the ratio in CAM_SetFocus; the
  bytes don't show which was written.
- **spr/spr_main.c:** why `'_'` ends the search for the first `'('` in spr_GetMapInfo. The u, v and recipZ of a vertex are set
  on one line in the original (also in DBG_FontPrint), so probably by a macro.
- **rnd/rnd.c:** what the two unused values in RND_Generate were for. All three older releases have the same lines.
- **lgt/lgt.c:** what `$f12` holds when LGT_SetDirPos calls Magmtx_RotateY. The checks that end in `for (;;) { }` were probably a macro.
- **msg/msg.c:** how the original wrote the 0x80 after every character. With message 0
  (`""`), Msg_GetTrngMsg reads 6 bytes into the padding after the string: zeros in the original. Check that once there is a
  link step.
- **game/game_mn3.c, game_wt.c:** the labelled bugs were read from the code, not tried in a running game. What the 28 kinds of concentration
  are, whether the calendar's names and prizes are real, and which hands bones 7 and 15 are isn't known. The `structure:` notes of `match` on
  game_MnuCharaSlct, game_MainPhysical and game_DispReSprite don't hold: 2001 has the same lines and jumps. Only 928 and 1048 in game_MnuCharaSlct stay open:
  `continue;` and `else` give the same instructions in both compilers.
- **game/game_mc.c, game_msc.c, game_sht.c, game_dat.c:** the labelled bugs, how the targets look and what a hit is worth were read from the
  code. That the card's times are in Japan's time zone is
  from knowledge of the library. The notes of `match` on game_mc.c and game_msc.c are layout: 2001 has the same statements on the same lines.
- **game/game_anm.c, game_bne.c, game_boy.c, game_nrt.c:** what the animations look like follows from tables, names and use, and nobody has
  listened to the voices. What `back_type` 1 and `save.skill._point[5]` stand for, what bone 11 is, which characters have the faces 8 and 14
  and what phrase 367 says isn't known. The `structure:` notes of `match` on game_anm.c don't
  hold. Four come from a call that a removed print left: its record has the line before it (940, 1380, 1571, 3288). The empty arms (592, 648, 3780,
  3982) are in 2001, too. Of the tests on 3926, 3934, 3938 and 4053 at most one can be `else { if ... }`: there is room for one brace more.
- **game/game_trn.c, game_cm2.c, game_rpl.c:** what each camera shows was read from the code, not seen on a screen. The note of `match` on
  game_GetUpPos doesn't hold: 2001 has the same arms on the same lines, and our compiler moved one. 12.344999 in game_TrainingExec is `8.23f * 1.5f` or
  `4.115f * 3.0f`; 2001 has the same number.
- **game/game_lcl.c, game_snd.c:** the labelled bugs were read from the code, not tried in a running game. What animation 260 (m191) is, and what
  `aim_free` and `make_pow_tbl_sw` do, isn't known. The row of spoken numbers 3044 to 3064 may be stored in reverse. The advice texts are
  pictures and weren't opened. 5.1925 in game_SetTgtPos isn't explained; 2001 has it as well, and nothing reads `aim_free` there either. `match`
  keeps notes on game_SndPlayCount (layout), and on game_SndPlaySpike and game_MakeIcon, whose code stands behind a `return;`: it doesn't know the lines that such loops leave.
- **game/game_drw.c, game_cs.c, game_emt.c:** the labelled bugs, and what the effects, lights and pieces of the courts look like, were read from
  the code. `match` keeps two notes on game_SetEmotionAnim that don't hold: 2001 has the jump of the `continue` that left no record here.
- **game/game_mnu.c, game/game_mn2.c:** the labelled bugs were read from the code, not tried in a running game. In the four functions with colour lists, that colNum is the array without a size is a reading; exactly
  one of the two tables is. What -2 from game_MemCardMain means isn't known. The notes of `match` on GetUpColor,
  game_MnuNameEntry, game_DispPlSprite and game_PhaseModeSlct (game.c) don't hold: 2001 has the same lines and jumps.
- **memcard/mcmain.c, MemCardSystemTerm:** of the notes of `match`, 393 is layout, and 1217 and 1219 don't hold: the compiler put the code behind the loop between its head
  and its body. 1328 is the head of a loop that can't be reached (docs/older-releases.md).
- **game/game_cam.c:** the banners come from the coordinates and the callers, not from the running game. How -0.6666667 and -0.33333334 were
  written isn't known. The empty arm in game_GetPlyr2dPos is in 2001, too, with something under it that left no code there either.
- **game/game.c, game/game_spr.c:** the labelled bugs were read from the code, not tried in a running game. What `gauge_efct_mode` does
  isn't known. The notes of `match` on game_PhaseTitle (329) and game_PhaseRanking (2704) don't hold: it doesn't count the closing brace of a
  loop, and the line break stands before the `else`.
- **ai/ai_cmn.c, ai_sv.c, ai_nt.c, ai_ntdb.c, ai_mv.c, ai_mvdb.c:** the labelled bugs and what the algorithms do were read from the code. Where 3.9,
  3.4, 2.9, 5.2 and 5.6 are measured from isn't known, nor whether the computer ever plays character 15, for which ai_SelectSpinType has no row.
- **ai/ai_bs.c, ai/ai_bsdb.c, ai/ai_team.c, ai/ai_rt.c, ai/ai_rtdb.c:** the labelled bugs were read from the code and data, not seen in the running game. The 40 lines after
  `return 0;` in the four doubles NetDash functions were the ordinary algorithm, switched off by that `return` in 2001 already. The short slices test
  `antcp_ball[hit_time].p.y > 1.5f` after high balls were ruled out, and pass topspin (2) to ai_SetCheckParam: probably oversights.
  Two score_bonus tables of ai_rt.c have no values for levels 5 to 8.
- **ai/, 10.885f or `11.885f - 1.0f`:** the bytes allow both. ai/ uses the difference: a metre inside the baseline.
- **kanji/, layout/, ipt/, calg/, cort/:** the labelled bugs were read from the code, not tried in a running game. Only IPT_ClearPad's is
  confirmed by the bytes. How 10.97 and 6.43 were written in cort.c isn't known; several sums give the same bits. cort.c
  has its own absolute value, `x >= 0.0f ? x : -x`, where ai/ has `x > 0.0f`.
- **RwV3dAdd:** a `do { } while (0)` in anm/rhsknanm.c and rwutl/rwutl.c only (RwV3dAddMacro in library.h), by 2001. The game's own code for MagVec used
  another macro.
- **ball/ball.c, plyr/plyr.c, anm/:** the labelled bugs were read from the code, not tried in a running game. 0.0445 in ball_NetProc has the bits
  of 0.0325 + 0.012, and 5.9, 4.9 and 10.885 in plyr.c may be court lengths less 0.5, 1.5 and 1.0; none of that is proven.
- **movie/, `volatile` on VoBuf.write:** a judgement, not proven. `f->count = f->write = 0;` matches only with it, but
  `f->write = 0; f->count = f->write;` matches without it (both compiled). tools/extract.py has the reasons.
- **movie/, `(&movie->voBuf)->count`:** plain members give other code there, so the original had macros that take the structure's
  address. Seven of them match at all their sites: readBufCreate (MovieStart), videoDecDelete and audioDecDelete (MovieStop),
  videoDecGetState, videoDecAbort and audioDecIsPreset (fileReadMain), voBufIncCount (decBs0). The names are guesses after Sony's
  sample player, so the expressions are written out.
- **movie/movmain.c:** 5992 in the size of the MPEG library's work area isn't explained.
- **movie/, tim2/tim2.c, tex/tex.c:** the labelled bugs were read from the code, not tried in a running game. The names of registers,
  pixel formats and sound-library numbers are from knowledge of Sony's manuals.
- **tex/tex.c:** only TEX_InitMdul, TEX_ReInit and TEX_SetPath are called directly. References by address weren't checked.
- **utl/utl.c, mem/mem.c:** the bugs labelled there were read from the code, not tried in a running game. Several statements on one
  line (memory type and allocation, for example) were probably macros. UTL_ReleasePreLoadTex and UTL_MemAlloc have calls whose
  result nobody uses: arguments of prints that 2001 has.
- **cdrom/cdrom.c, sound/, memcard/, dsound/:** the labelled bugs were read from the code, not tried in a running game. What the last 8
  bytes of a merge file's 32-byte entry are isn't known. sceMcTblGetDir is aligned to 64 bytes, probably in Sony's typedef.
- **cdrom.c (490, 535), sound/iop.c (60):** the delay loops had a `;` or a print that is gone in their body. dsound.c (513) printed names there in 2001.
- **sound/sound.c, sound/remote.c:** the driver commands without a name (0x20; 0x5010 is where the sounds start in the sound
  memory, by a print of 2001, and 0xFCC a mask of mixer inputs). The names given for the sound
  library's functions and registers, and disc status 10 for "paused", come from knowledge of Sony's libraries, not a header.
- **compress/decode.c:** DecodeRunLen never ends in mode 3, and Compress_DecodeDataCallBack passes data with the wrong header.
  Both were read from the code, not tried in a running game. Nothing uses those paths.
- **ai/ai_main.c:** the two halves of ai_ChkMovePriority aren't symmetrical in two places, marked "guess". The distances 3.5, 4.5
  and 7.4 have no explanation. ai_SetNextAlgType has no caller; in May 2001 Ai_Exec called it where 2001 has an empty else.
- **plyr/plyr_dat.c:** what the 28 columns of plyr_concentration_tbl stand for (see Score_GetPhase, game_GetPointStat).
- **panm/panm.c:** why animation 234 has a total of 380. PANM_DispDebugInfo printed a row of the shot table, by 2001; so 0.465582 is the distance
  from the wrist to the middle of the racket.
- **anm/skinanim.c:** 0xA0020000 in SkinAnimSetBuff is read as the address its data file was linked at; the file isn't here to check.
- **game/game_tbl.c:** what phase 33 and characters 63 and 5 mean.
- **`x - -90.0f`** stands 4 times next to `x - 90.0f` (PANM_SetRotation, game_anm.c twice, game_lcl.c). `x + 90.0f` gives other code, so the -90 is the
  original's. It could come from a macro such as "within d of a"; none is defined.
