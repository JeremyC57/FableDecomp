# C_NMIX_17 (lane 3): IN PREPARATION since 29 December 04:05. Head 4c8d6bf941
Work folder lanes/CB3/n17 (mv.py own copy, try.sh ROW.. = own bytes, src = prepared texts, cat.tsv = flags/tests, inc/engine = trial headers); input lanes/CB3/in/C_NMIX_17.
Sources are written by hand into in/C_NMIX_17/src (the staged text ord/C_NMIX_17 is only the start). Headers changed so far: engine/CSalCpuInfo.h (switch _DATA), engine/CodaEnvironment.h (switch _SETTERS).
04:50: own bytes EQUAL and text final: 00c40c70 00c40cc0 00c40cf0 00c6b260 00c6b3a0 00c6b490 00c6b5d0 00c74360 (+ thin 00c74420 00c74450 00c74480 012167d0) 01224c20 00c52e40 00c59960 00c888a0 b0 c0 d0 e0 f0 00c88900 00404a90 00405350 00542140 009a25d0 007ed2c0 0095f9a0.

(second agent, from 04:15 UTC of the machine clock) try0.sh = the same on n17/src (prepared texts, starting point of the 27 rows left)
Second agent: rewritten on shared headers and own bytes EQUAL: 00cb80f0 (= CRuntimeScriptedEntityPersist::Clear, two PDBs) 00cb7ee0 00cb8230 00cbd670 (= CVectorMap::Insert, FableWin) 00cb97b0 00cb8440 00cb94d0 00cbada0 00cbd310. New header switch: engine/CRuntimeScriptedEntityPersist.h _MEMBERS. 00cb9740 has no edit: leaves the kit.
Second agent: also 00cbac70 00cbb4d0 00cbbad0 00cbc580 00cbc660 (shared STLport heap text / CVectorMap.h) EQUAL. Then the village rows 0065*, cd27b4 cd2c1e cd2eb6 cd3119, d68f00 d80c30, e81d10.
Second agent: 0065ac83 0065fbe1 0065c36e 0065b598 (real CThing headers), cd2eb6 cd3119 (__copy_ptrs / __copy_backward_ptrs), cd27b4, cd2c1e (??_G pair) EQUAL. n17/trim.log + n17/tr = switches that change nothing taken out. Left: 004ab8f0 d68f00 d80c30 e81d10, then tests.
Second agent: d68f00 d80c30 EQUAL (header switches CQ_HangingTreeEvilScript _DTOR_DECL, CQ_HeroSoulsBriarScript _CTOR); all trial headers in n17/inc/engine.
Second agent, 04:50: tests of all rows as bodies in n17/tests_a.py, tests_b.py; n17/mkt.py C_NMIX_17 OBJDIR [ROW..] writes in/KIT/tests; n17/rt1.sh OBJDIR ROW.. = tests + error control (rt_a.log, rt_b.log). Not yet: tests of 007ed2c0 0095f9a0 009a25d0 00c52e40 and the c74360 family.
