# What the numbers mean

The game's constants have no recorded names, so they stay numbers in the source (AGENTS.md). This is what they mean, with the evidence
where it isn't obvious. "Draft" means that it was read from code that wasn't finished then: check it when you finish that file.

## `phase`, `next_phase`, `prev_phase`, `phase_after_exit`, `phase_after_replay`

The index into `game_func_tbl` of GAME_Exec (game.c), so these are certain:

| | | | |
|---|---|---|---|
| 0 Init | 11 CourtSlct | 22 FormSlct | 33 Emotion |
| 1 DrwInit | 12 CharaSlct | 23 InitDemo | 34 Result |
| 2 SlctLanguage, not used | 13 Option | 24 InitMatch | 35 Lose |
| 3 ChkMemCard | 14 WstartEntry, not used | 25 IntroMatch | 36 Chanpionship |
| 4 Title | 15 TourSlct | 26 InitSet | 37 AllClear |
| 5 Movie | 16 NameEntry | 27 InitGame | 38 Growth |
| 6 ModeSlct | 17 Physical | 28 InitPoint | 39 Ranking |
| 7 MiniSlct | 18 QandA, not used | 29 InitService | 40 Ending |
| 8 GameformSlct, not used | 19 PlyrTypeSlct | 30 IntroVs | 41 AbortGame |
| 9 VsSlct | 20 StyleSlct | 31 InGame | 42 Term, not used |
| 10 SetSlct | 21 NtnltySlct | 32 Replay | 43 Exit, not used |

"Not used": no constant with that number is stored in any of the five members, in any file.
A match runs 24, 25 or 26, 27, 28, 29, 30, 31, then 32, 33 and phase_after_replay (28 next point, 27 next game, 26 next set,
34 the match is over; 29, 37 and 39 in the mini games). -1 in next_phase and phase_after_exit means nothing yet.

- `stat` is the phase's own step. GAME_Exec sets stat, timer, enter_timer and exit_timer to 0 at each change. In the menus 100 (99 in
  some) is the closing step.
- `timer` counts frames, but not while the game is paused, a pad is missing, or inchiki_ball_timer runs.

## `game_mode`

0 training, 1 world tour, 2 a single match, 3 shooting, 4 team, 5 music; -1 in the main menu. Evidence: game_PhaseModeSlct and
game_PhaseMiniSlct set it right beside game_InitArcadeModeWork (1), game_InitShootingModeWork (3), game_InitTeamModeWork (4) and
game_InitMusicModeWork (5); game_PhaseInitMatch calls game_InitTrainingModeWork for 0. 2 is what the demo uses, and the entry
that asks for singles or doubles. In names, "Arcade" is the world tour, "Exbition" a single match.

## Players

- `plyr[i]`: singles 0 against 1; doubles 0 and 1 against 2 and 3; team mode 0, 1, 2 against 3. `team` is 0 or 1 (game_PhaseModeSlct,
  game_InitTeamModeWork). Partner `i ^ 1`, opponent `(i ^ 2) & 2` (game_InitPlyr); in the team mode the partners go round, 0, 1, 2, 0, and 3 has none.
- `end`: 0 the near end, 1 the far one; it turns the sign of x and z.
- `plyr_ptn` (from the is_cpu values that game_PhaseVsSlct sets): singles 0 one player against the computer, 1 two players, 2 only the
  computer; doubles 3 P C - C C, 4 P P - C C, 5 P C - P C, 6 P P - P C, 7 P P - P P, 8 C C - C C. In 5 the second player has
  plyr[2] and pad 1 (game_SetGamePad). The mini games set 1, the team mode 6.
- `chara_no`: 0 to 14 the game's own players, 15 the player that the user has made (PLYR_IsOriginalChara, PLYR_GetName). While the
  players are chosen, 15 to 18 are the four places of plyr_save_buf and 0x40 is set as long as the choice isn't made
  (game_ChrSlctGetName, game_GetCharaSlctActiveCpu).
- PLYR.stat: 0 server before the toss, 1 server tossing, 2 returner before the return, 3 partner at the net, 4 in the rally
  (PLYR_Init2, game_ChkCharge, game_CpuExec, game_Shot).
- `turn` is the team that must hit next, `get_team` the one that got the point, `last_hitter` a player.
- `is_turn` of PLYR is `turn == team`.

## The state of a match

- `score_result`: 0 only a point, 1 the game, 2 the set, 3 the match (returned by Score_AddPoint). In the music mode 3 is used for "all done".
- `score.set_compo`: 0 only a tie-break, 1 first to 3 games, 2 a whole set; `total_set` 1, 3 or 5 (score.c, game_PhaseSetSlct).
- `score.point`: a number of points, not 15 or 30. game_SetPointIdx turns it into an index of point_str: 0, 15, 30, 40, advantage, deuce.
- `vs_com_flag`: 1 if the other side of player 0 is only the computer (game_PhaseInitMatch).
- `anm_stop[i]`: 0 runs, 1 GAME_Exec ends the animation at the end of this frame and sets 0, 2 the player stands still
  (game_AnimExec skips them).
- `pause_mode`: 0 no, 1 just paused, 3 paused after one frame in 2, 4 leaving the pause. `& 1` means that time stands still. Nothing
  stores 2 any more: a step by one frame (guess, from game_PauseMenuExec). `pause_csr`: 0 go on, 1 leave, 2 help.
- `intro_vs_mode`: 0 the presentation before the first service is still to come, 1 done or not wanted.
- `drw_init_stat` (game_DrwInit): 0 menus only, 1 everything, 2 only the opponent (later rounds of the tour), 3 court and
  sprites, 5 ready. 4 isn't used.
- `scene_change = 1` asks for a change of scene, which game_DrwExec starts after the picture; with 2 it takes the effect of an emotion (9). Who sets 2 isn't known.
- `wt.tour_end`: bit 0 says that the season is over (game_PhaseGrowth, game_PhaseRanking).
- `msc_rslt` (game_msc.c): 1 the word is done, 2 a wrong letter, after which the same word comes again, 3 no balls left.
- `rply_event_mode`: 1 the rally as it was, from the last events; 2 to 9 one shot from several cameras; 10 saving replays for the
  developers (game_PrepareRplyEvent).

## Cameras

- The numbers of all cameras are at game_calg_tbl (game_CalgExec, src/game/game_cam.c), and the head of that file says how they are grouped.

- `cam_idx`, the index of `cam` and `calg`: 0 to 3 are for play (the user switches), 4 is for presentation, replay and emotion, 5 the
  developers'. Their first algorithms are 0, 10, 12, 11, -2, -3 (calg_no in game_InitCam).
- `next_alg_no`: an index of game_calg_tbl (game_cam.c). In game.c: 0 All, 7 Service, 15 IntroVs, 18 Training, 21 Music, 22 Shooting,
  67 to 69 DemoReplay00 to 02. -1 no change, -2 keep still, -3 by pad (src/calg/calg.c).

## Arguments and results of common functions

- game_SndPlaySystem: 0 decide, 1 choice, 2 cancel: effects 2000 to 2002, DSOUND_SE_SYS_DECIDE, _CHOICE and _CANSEL.
- game_PlayBgm: 0 menu, 1 the match (by court), 2 a lost match of the world tour (game_nrt.c), 3 ending, 4 victory, 5 defeat, 6 growth and rankings, 7 title.
- game_SetDispSituationTsk: 0 break point, 1 match point, 2 change of ends, 4 tie-break, 5 replay, 6 demo. 3 has the picture of 2 and
  nothing passes it. Evidence: game_PointProc and the callers in game.c.
- game_SetDispJudgeTsk: 0 let, 1 fault, 2 double fault, 3 out (game_FirstBoundProc).
- game_SetDispPointTsk: 0 the points, 1 the games.
- MEM_SetType2: an index of the 48 names in game_DispMemInfo (game_lcl.c): 0 DEFAULT, 1 INIT_BALL, 2 ON_GAME, 3 INTRO_VS,
  4 INIT_PLYR, 5 CHARA_LGT, 6 INIT_COURT, 7 ANTCP_BALL, 8 PLYR_LOAD_BUF, 9 PLYR_REPLAY_BUF, 10 SKADATA, 11 SKINFRAME, 12 CAPTURE,
  13 ANIMATION, 14 MC_SPR, 15 MC_SAVE_UVTEX, 16 DRW_INIT, 17 TITLE, 18 MODE_SLCT, 19 GAME_FORM, 20 VS_SLCT, 21 SET_SLCT, 22 COURT_SLCT,
  23 CHARA_SLCT, 24 OPTION, 25 NAME_ENTRY, 26 PLTP_DMS, 27 Q_AND_A, 28 PLYRTYPESLCT, 29 STYLE_SLCT, 30 NTNLTY_SLCT, 31 FORM_SLCT,
  32 RESULT, 33 GROWTH, 34 GAMEOVER, 35 ENDING, 36 TEX_DIC, 37 MOVIE, 38 MUSIC, 39 MATCH, 40 WSTART, 41 TRAINING, 42 MINIGAME,
  43 PHYSICAL, 44 WIN, 45 LOSE, 46 RANKING, 47 SHOOTING. game_PhaseMiniSlct uses 24, OPTION.
- Memcard_SetMode has a recorded enum, MC_MODE in types.h; game.c uses its names. The number in game_MemCardMain is another one: 0 save,
  1 load, 4 the check at the start.
- TSK_Set's first argument says at which point of the frame the task runs (game_DrwInGame, GAME_Exec, main.c): 0 and
  -1 the main loop, 5 after the phase, 7 inside game_DrwCourt and only in training (it runs on in the pause), 6 after the 3D scene, 1 the 2D displays under the layouts (not when
  hide_game2d_flag is set), 2 over them, 4 after those, 3 last, the advice, 8 training. In game_DrwInGame types 6, 1, 2 and 4 don't
  advance while the game is paused.

## Buttons

Buttons (`btn & 0x...`): 1 L2, 2 R2, 4 L1, 8 R1, 0x10 triangle, 0x20 circle, 0x40 cross, 0x80 square, 0x800 start, 0x1000 up, 0x2000 right, 0x4000
down, 0x8000 left: the bits of Sony's libpad. In messages, half-width katakana draw buttons: 0xA4 square, 0xBC circle, 0xBD triangle, 0xD7
cross.

0x840 start or cross: the menus' "yes". 0x10 triangle: "no". 0x11000 up, 0x24000 down, 0x48000 left, 0x82000 right: the pad or the left stick
(0x10000, 0x20000, 0x40000, 0x80000 in src/ipt/ipt.c). `btn_r` where the cursor repeats while the button is held, else `btn_e`.

## Shots, misses, concentration and advice

From game_lcl.c, unless something else is named.

- `charge_btn`: 0x80 square flat, 0x40 cross slice, 0x20 circle topspin, 0x10 triangle lob. A smash with topspin becomes flat.
- `charge_cnt`: frames for which the button has been held, 0 when it isn't. A negative value would count up first, but nothing
  stores one. `charge_cnt_rec`: the value when it was
  let go. 20 is a full charge, 10 for a volley or a lob.
- `swing_cnt`: 0 no swing, then counts up from 1; the ball is hit when it reaches `impact_cnt`. The swing ends
  once it is past that and at least 6.
- `lock`: the player has the ball and the animation leads them to it. `lock_ready`: near enough for it.
- `miss_type` (game_SetImpact), what made the shot harder: 0 nothing, 1 a volley from far back, 2 a ball taken soon after its bounce, 3 little
  time since the opponent's shot, 4 a fast ball, 5 out of reach. 1 and 2 agree with the coach's messages in game_trn.c.
- `panm->shot.level`: how far the player has to reach, 1 near to 4 far. `panm->status`: 0 wait, 1 move, 2 lock, 3 service, 4 shot, 6 emotion
  (the table at the head of game_anm.c).
- Animation 241 (m168) is the underhand service, which is `drop_shot` with shot_type 3 and the last entry of game_toss_up_info.
- `concentration` 0 to 1 is the "mentality" of the messages; `(int) (concentration * 2.5f)`, at most 2, is the number of lamps less one (game_spr.c).
- `concentration_skill[28]`: 0 to 2 early, middle and end of the match (Score_GetPhase); 3 own match point, 4 the other's; 5, 6 the same for the set; 7
  first point of a game, serving, 8 returning; 9 tie-break; 10 ahead by one before the game point, 11 behind; 12 a game point with the other at 0, 13 with
  oneself at 0; 14 own game point, 15 the other's; 16 ahead in games, 17 behind, 18 level; 19 at the back, 20 at the net, 21 and 22 the same for the
  opponent; 23 first service, 24 second; 25 returning a first service, 26 a second; 27 a rally of 11 shots or more.
- `skill._point[]`: 0 service, 1 forehand, 2 backhand, 3 volley, 4 smash (game_GetSkill).
- `advice.no` and the bits of `advice.enable_sw`, see game_CheckAdvice: 1 late (2), 3 flat shot out (8), 4 hard shot at a fast ball (0x10), 5 rising
  shot (0x20), 6 weak (0x40), 7 long volley (0x80), 8 passing shots only and no lob, 9 always to the middle (0x200), 10 short cross out (0x400).
- `GameAto.type`: 0 a round mark of the ball, 5 a long one, 1 to 4 the players' feet.
- `ball.let` is set for every ball that touches the net before its first bounce (ball_NetProc); only a service is called.
- Sound effects: 1016 and 1017 applause, 1018 "ahh", 1015 a whistle from the audience. See the tables in game_snd.c.

## Memory card, music and shooting

- `mc.focus`, 0 to 51: the step of the memory card, FOCUS_INIT and so on in library.h. The names are the strings of seqname in game_MCprintSeq.
- What MemCardSystemSeq returns: at MemCardSystemTerm.
- `DateStruct.stat`: 0 a file, 1 the panel for a new file, 2 broken. GlobalDate[0] is the system data.
- `lwsh->rno[0]`: 0 to 2 play, 3 the stage is done, 4 no balls left, 5 all done. `Shooting_Target.damage` bursts at 3 (0 green, 1 yellow, 2 red).
  `sparts.type` is the points in hundreds. `shooting_result` 1: all stages done.
- `trng_ball_wait` counts down to the next ball in the music mode, too. `mini_game_lgt[0]` is set by colour only, 1 and 2 have a direction.
- In game_anm_param, a speed is `x * 1.2f`.

## The world tour

- `chr_no` / `chara_no`: 0 to 7 the game's men, 8 to 14 its women, 15 the user's player, 20 to 49 made-up men, 60 to 89 made-up women
  (game_GetZakoData).
- `wt.month` from 0 (January) to 10 (the Masters), `wt.week` from 0. `wt.trnmnt_no`: the user's tournament, an index of the calendar game_tour_sche_men
  or _women; -1 none.
- `GameTourSchedule`: round_num 3 (8 players) or 5 (32, the four Grand Slams); place an index of nation_name in game_mnu.c; cort_type 0 to 8 as in
  cort.c; prize_money in thousands.
- `GameTournament`: draw players, total_round rounds, round the ones played; chr_no[i] and chr_rslt[i], the wins of the player at place i. The
  user is at place 0.
- Prize money: 36% for the winner, 16% for the finalist, then 8%, 4%, 2%. The ranking is the order of the season's prize money (rnk_chr_no,
  rnk_money, 47 places); ranks count from 0.
- `wt.tour_end`: 0 first season, 1 it is over, 2 second season (on the other sex's tour, only after finishing as number 1), 3 that is over. So
  bit 0 says that a season is over.
- The Masters are for the first eight of the ranking.
- `save.growing`: TRUE from the start of a career to the end of the season. A finished player doesn't grow any more.
- `growth[idx]` and `skill._point[]`: 0 to 1000; 0 serve, 1 forehand, 2 backhand, 3 volley, 4 smash, 5 footwork. idx 0 at the start of the career,
  1 before and 2 after the week's growth. game_GetLevel makes 0 to 4 of it, one for each 200.
- `skill.footwork[]`: 0 forwards, 1 backwards, 2 sideways (game_anm.c and game_lcl.c).
- `cpu_level`: 0 to 8 (game_WtSetCpuLevel).

## Menus of game_mn3.c

- The pictures ch01 to ch07 are chara_no 0 to 6, ch08 to ch14 chara_no 8 to 14. chara_no 7 has no place in the choice of the characters
  (charno_data).
- In the choice the places are y * 3 + x; 14 to 17 are plyr_save_buf[0] to [3]. `decide`: 0 choosing, 1 the level of the computer, 2 done.
- Pictures of the tournaments: co000 and on for the men, co100 and on for the women.
- `cpu_level` is shown as 1 to 9. Levels of growth: 0 is E, 4 is A.
- Physical test, `game->stat`: 0 and 1 load, 2 start, 3 run, 4 weights, 5 reflexes, 6 results, 7 leave (to phase 20). Results 0 A, 1 B, 2 C: run under 4.5 s,
  under 6 s; weight over 150, over 100; reflexes over 16, over 10.
- `phlw->command`: 0 raise the left flag, 1 the right one, 4 lower the left one, 5 the right one; 2, 3, 6, 7 the same with "don't", kept by not moving for
  60 frames.

## Animations

- The head of src/game/game_anm.c has the full list: panm status, direct, move.type, shot.type, hand, level, height and the ranges of the animations.
- `ball.time` counts from the last hit (BALL_InitShot), so hit_time and the index of antcp_ball are frames after that hit.
- `shot.hit_simulate` 1: the chosen shot can be reached. `shot.hit` 1: the racket will meet the ball. `shot.unable` 1: too far away, no swing.
- game_AnmCheckShot: 1 a shot begins, 2 it has ended. game_AnimCheckSwingTime: 0 not yet, 1 now, -n frames late.
- 1.15 is the scale at which players are drawn, 1.85 the height of the model. The arm bones are in inches: 10.2068 and 8.3799 times 0.0254.

## Training and replays

- game_calg_tbl 23 to 31 are game_CalgReplay1 to 9, chosen by the number of recorded shots (game_SetReplayCalg): 1 shot 23, 2 shots 24, 4 shots
  26, else 24 or 25 by chance, and 28 for a ball close to a line or one that nobody reached. 27, 29, 30 and 31 are never chosen.
- rply_event_mode, now from finished code except for game_PrepareRplyEvent itself: 2 A A A B, 3 A B B B, 4 A A B B, 5 A B, 6 C, 7 D, 8 E A B (E shows
  the shot before), 9 E D: the groups of cameras in game_cam.c. 3 and 4 are never set.
- MAIN_SetFPS(15) while a replay runs is half speed: replays run at 30.
- trng_level: 0 serve, 1 stroke, 2 volley, 3 smash, 4 deep stroke, 5 short stroke, 6 flat and slice serve, 7 flat stroke, 8 flat volley,
  9 drop shot, 10 and 11 strategies. The coach is player 1.
- shot_mask: buttons that count as not pressed. trng_ball_wait counts from -30, also used by the music mode for something else.
- The three demos were recorded at 60 frames a second: in the 50 Hz releases a demo's animations still advance by 1/60 s a frame (game_ReplayAnim).

## Drawing: changes of scene, courts, models, emotions

- **The effects of a change of scene** (work[0], cs_alg_no): 0 RotateWiper, 1 ExpandRect, 2 Slide8Rect, 3 GridExpand, 4 RotReductionGrid, 5, 6 and 10 CrossFade,
  7 Split4Rect, 8 AlphaDiagonal, 9 RotateBorderLine, 11 FrameBlur. cs_alg_no goes round through 0 to 7.
- **calg_no** of game_InitCam, checked: right.
- **cort.type**, from the folders in game_LoadCourt: 0 hard evening, 1 clay, 2 lawn, 3 indoor, 4 hard night, 5 hard, 6 clay evening, 7 lawn evening, 8 indoor 2,
  9 omni, 10 training, 11 shooting, 12 music ("evening" for the e in hrde, clye, lwne is a guess). **cort.surface:** 2 has the clouds of turf.mrg, 1 those of
  raise.mrg.
- **chara_lod:** 0 the simple model, skin[0]; 1 the better one, skin[1]. **racket_lod** 2: the player whose emotion is shown.
- `emotion_ball_stat`: 0 no ball, 1 the ball is to be placed, 2 it moves (game_MoveEmotionBall, game_DrwShadow).
- In phase 33 `rply_plyr_no` is the player that the camera shows. `emotion_anm_no` 261, 262, 268 and 269 are those with a ball.

## Players that the user makes, and the options

- A new player goes through the phases 16 NameEntry, 19 PlyrTypeSlct (or 17 Physical), 20 StyleSlct, 21 NtnltySlct, 22 FormSlct, then 15 TourSlct.
- `menu_csr_ary` while the look is chosen: 0 face, 1 clothes, 2 height in cm, 3 left-handed, 4 racket. In the options: 0 volume, 1 mono, 2 to 5 the
  switches turned round (0 is on). `save.wear` and `save.racket` of a new player start at 20.
- Faces: 0 to 7 and 16 are men (game_IsMaleFaceChara); 7 can't be chosen.
- `save.growing`: see the world tour. Without it the tour goes on at phase 38, Growth.
- CORT_GetSurface: 0 hard, 1 clay, 2 grass, 3 carpet, 4 omni (court_str in game_DispMtSprite). `option.court_sw[type]`: 1 if the court can be chosen;
  game_MtMain opens 0 Australia, 6 France, 7 England, 4 USA, 8 Masters.
- game_MemCardMain returns 0 while it works, 1 or more when it is done, less than 0 when it failed or was left; -2 is handled apart in
  game_MnuOption and game_MtMain (not worked out).

## The court, the ball and the players

- PLYR: shot_type 0 stroke, 1 volley, 2 smash, 3 serve. spin_type 0 flat, 1 slice, 2 topspin. The bits of PLYR_SHOT_RECORD are explained at
  PLYR_SetShotRecord (src/plyr/plyr.c).
- BALL.stat: 0 in the hand, 1 a trick before the serve, 2 tossed up, 3 served, 4 in play, 5 dead.
- 0.0325 is the ball's radius, 1.067 the height of the net at the posts, 4.115 half the width of a singles court, 6.4 the service line,
  11.885 the baseline. Gravity is `9.8f / 60.0f / 60.0f`, also in game_BallBounce and game_MusicDrwTgt.
- `skill.stroke[side][mode][course][spin]`: side 0 forehand, 1 backhand; mode 0 return, 1 rally. The names are in the string tables of
  game_GetSkill.
- Court lengths that the original wrote as sums or products (the bits fit no plain decimal): 0.54600006 is `0.91f * 0.6f` (0.91: the net in
  the middle), 1.4100001 `0.91f + 0.5f`, 5.7299995 `8.23f - 2.5f` (8.23: the width of the singles court), 3.1149998 `4.115f - 1.0f`, 5.4849997
  `4.115f + 1.37f` (1.37: a doubles alley), 10.969999 `8.23f + 1.37f * 2.0f`, 6.2000003 `6.4f - 0.2f`, 5.1000004 `6.4f - 1.3f`. 10.885, 9.385 and 8.885 have the
  same bits as `11.885f - 1.0f` and so on, and are written that way. 7.4, 6.9 and 5.9 stay numbers.
- More of those sums: 2.6149998 `4.115f - 1.5f`, 3.4149997 `4.115f - 0.7f`, 4.4849997 `4.115f + 1.37f - 1.0f`, 2.7424998 `(4.115f + 1.37f) / 2.0f`, 2.3514285
  `4.115f / 1.75f`, 1.2999727 `(11.885f + 11.885f) / (11.885f + 6.4f)`. Two double expressions in ai_nt.c and ai_ntdb.c prove `6.4f + 1.0` and `11.885f + 1.0`; the
  other 7.4f have the same bits either way and stay plain.
- A computer player's `power` times 20 is the number of frames for which the shot is charged. `tgt_z` is a depth: the game takes `-fabsf(tgt_z)`.
- x > 0 is the player's right at both ends in AI's places. fore_sgn is 1 for a forehand, -1 for a backhand. course: 1 right, 2 left, 0 middle.
  save.type: 0 net player, 1 all-round, 2 hard hitter, 3 stroker (`name_type` in game_mn3.c: pt_NETP, pt_ARND, pt_HHIT, pt_STRK). game_mode 4 is the team mode: three people
  against the computer.

## Sound effects

`dsound_se_name` in src/dsound/dsound.c has the original names of the 131 effects, by bank: DSOUND_SE_SHOT_FLAT_H is bank 0, effect 0. The
index for Sound_PlaySe and Sound_PlaySeParam is bank * 1000 + effect. So the numbers in game_snd.c and its callers have known names.
