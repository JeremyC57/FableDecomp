# runs/tvb (agent DEF14, 2026-12-06): 0x0067D6B0 port + the CBlurredAttitudesDef R1 opt-in (PRIORITY def15; def13_ctl ruling 3, NAME_FIXES 1)

land_scripted run dir, 3 rows, worktree wt_DEF14 (HEAD 1a7e028c2c). HEADERS/engine/CBlurredAttitudesDef.h (add-only opt-in) lands first, then TABLE_CHANGES
delete, then the unit (0067c520 owner before its thin row 0067c4d0; 0067d6b0 is independent of the owner but needs the header).

- **Header (add-only):** `FABLE_RETAIL_CBLURREDATTITUDESDEF_IMPLICIT_CTOR` wraps the existing `CBlurredAttitudesDef();` in `#ifndef` (R1: Ego_r + FableWin
  mark the default ctor compiler-generated); the size assert is pinned `FABLE_STATIC_ASSERT_AT(16, ...)` at its old line. hdrcheck2 CHANGED default=same,
  PASS29=same (cpp-err as HEAD), IMPLICIT_CTOR=same; includer proof 4 rows (src+tests) 0 differ (evidence/INCLUDERS.txt, HDRCHECK2.txt).
- **0x0067D6B0 `??$TransferVectorOfSubComponents@VCBlurredAttitudesDef@@@CPersistContext@@QAEXAAV?$vector@...@std@@@std@@@Z` (R522-7 PORT):** off the
  row-local CBlurredAttitudesDef (18 placeholder virtuals) / `vector` stand-ins onto the shared CPersistContext.h body (as 0x004769D0 et al., /O2 here) and
  engine/CBlurredAttitudesDef.h with the owner 0x0067C520's define set. With the declared ctor, the resize(n) COMDAT called ??0 out of line (84 B, NEQ and
  leaf-referenced v retail 0x0067D610's 151 B); with the IMPLICIT_CTOR opt-in it inlines the implicit ctor as retail does: every COMDAT this TU emits is
  symeq-identical to the owner's (evidence/SYMEQ.txt: ??0CBlurredAttitudesDef f79d3fc04046, resize(n) 1fd703176931, resize(n,T) 3f253a27868a,
  ??4CBlurredAttitudesDef / __copy = 0x0067C520's). One NEQ pick-any: ??4CDefClassBase@@QAEAAV0@ABV0@@Z 102 v 77 B at 0x00431F10, not leaf-referenced,
  symeq 9a72e75e50a5 = the landed 0x0067C7E0's and 0x0067C520's copy (def13_ctl ruling 1, same waiver).
  The row now references 0x0067D610 by its Ego_r spelling; TABLE_CHANGES deletes the made-up ?resize@?$vector@VCBlurredAttitudesDef@@@@QAEXJ@Z (this row was its
  only witness). 0x0067D6B0 itself stays split_unknown: COpinionReactionManagerDef::Transfer 0x00679740 still binds the made-up
  ?TransferVectorOfSubComponents@CPersistContext@@QAEXAAUCBlurredAttitudesDefVector@@@Z (T3 nf311 binder port, not this run: NAME_FIXES 1).
- **0x0067C520 owner, R1 form:** the IMPLICIT_CTOR define, the row's `CBlurredAttitudesDef::CBlurredAttitudesDef() {}` dropped. evidence/pk_head_0067c520.tsv v
  pk_new_0067c520.tsv: identical line for line (69) except ??0CBlurredAttitudesDef strong -> pickany (EQ 60 B both); 0x0067C4D0 / 0x0067CDD0 / 0x0067D610 EQ.
  (A symeq pass over every T / R symbol of both objects also printed no difference, same object order; objects not kept.) s_unit_check OK. Closes
  def13_ctl ruling 3 for this class. **0x0067D610** (the unit's other thin member, unchanged source, not in rows.txt) gets its bytes from this owner: EQ above.
- **0x0067C4D0:** Option S thin row of the owner, comment updated only (it is now the implicit ctor's COMDAT).
- **Census (NF532-4, evidence/CENSUS.tsv, 39 HEAD sources naming CBlurredAttitudesDef):** ??0 3 x f79d3fc04046, resize(n) 3 x 1fd703176931, resize(n,T) 4 x
  3f253a27868a, ??4CDefClassBase 6 x 9a72e75e50a5: every landed copy equals this run's.
- **Checks:** strict new RELOCATION_MATCH PASS x3 (graded with FABLE_ROOT = a symlink sandbox holding rows/0067c520.cpp; HEAD tests unchanged, all
  self-contained); pk: 0067d6b0 new 1 NEQ (the waived ??4CDefClassBase), 0067c520 / 0067c4d0 = HEAD (1 each, the same line); relsym 0; vtgate2 GATE2 OK x3
  (4 vftables each); ppcheck same x3; s_unit_check OK for the 0x0067C520 unit (sandbox with every run row, --objdir); tracker = EXPECTED_MOVES (1).
