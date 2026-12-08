# 0x00D109F0 NScript::CQ_BanditCampBossBattleScript::BanditKingMissionProcess -- HELD: compile-order residue (object mode) + frame residue
- Plain form `00d109f0_plain.cpp` (T1B11 draft + generated FOR guard on the walls loop, TE_T exits): 3860 v 3890, cs 3 (the Theresa movie dtor).
- R-T1B13-1 oracle (held/00d0fe80/binlf.py, ~CScriptGameResourceObjectMovieBase forced to c2's budget path): both movie dtor sites B r=1
  (IL 47, share 5992 / 5587) -> size 3890 EQ, call sequence EQ (cs 0), but frame 0xAC v 0xA4 and 29 slot pairs remain.
- The FITTED do-while(0) movie scopes (`00d109f0_dowhile_size_eq.cpp`) give the identical state (3890, cs 0, 0xAC, 29 slots).
- Frame residue: retail packs the Theresa locals into the intro block's slots (Theresa movie 0x5C = intro seh_king, seh_sister 0x48 = intro
  movie, sister 0x2C, king_health 0x4C; top-relative). Logged, no change (all 0xAC): sister declared inside the cast scope; Theresa STB order
  king/sister/hero and sister/hero/king; intro order hero/king; plus T1B11's 256-shape loop-guard sweep (failed_shapes_sw1.txt) and
  /d2inlT40..150. A c2 frame-packer trace (pending/2026-12-08_c2barrier phook.py) timed out at 900 s (run 1); run 2 (1700 s limit) was stopped after about 5 minutes once the row was held. No packer data.
- Whether object mode's compile order also fixes the frame (other callees' paths changing temporaries) is open.
