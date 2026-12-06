# runs/orm (agent DEF13, 2026-12-06): 0x00679560 COpinionReactionManagerDef ctor port (PRIORITY def14; the last ??1CParentDefClassBase debt row)

1 row + 2 add-only header opt-ins (HEADERS/), worktree wt_DEF13 3e0ee609b4. DEF12's runs/orm with the two blockers settled.
- **Form (R522-7 PORT, DEF12's):** engine/COpinionReactionManagerDef.h (the Alloc 0x0044C2E8 define set) over CParentDefClassBase.h (FABLE_RETAIL_CPARENTDEFCLASSBASE),
  CBlurredAttitudesDef.h PASS29. New here: FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY (the NF178b pattern): the TU references the five map _M_erase COMDATs, all bound
  in reloc_bindings (witness 0x00678460, whose row uses the same form), instead of emitting /O2 copies; DEF12's two unmatched _M_erase NEQ (0x004507FB / 0x004DA360,
  retail's are the /Os explicit-instantiation rows) are gone.
- **Headers (granted, BRIEF_DEF13):** engine/CReactionFrequencyTraitsArray.h `FABLE_RETAIL_CREACTIONFREQUENCYTRAITSARRAY_CTOR` (inline user ctor, unsigned 79-step
  loop = retail `jb`; dtor 0x0067A520 declared; both PDBs user-declared) with the size assert pinned at its old line (FABLE_STATIC_ASSERT_AT(15, ...): the opt-in
  moved it, which changed the typedef name in the 2 landed includers until pinned); engine/COpinionReactionManagerDef.h `_DTOR_DECL` (virtual ~ 0x00678460).
  hdrcheck2: both CHANGED, default and every macro =same; transitive includer proof 3 + 3 rows, 0 differ (evidence/HDRCHECK2.txt, PP_INCLUDERS.txt).
- **pk:** 2 NEQ pick-any (?clear of the <EOpinionReactionType,bool> / <EOpinionAttitudeType,float> trees, 41 v 51 B): symeq-identical (0553e1ab9cc8 / 8ac65f869704)
  to the landed ~COpinionReactionManagerDef 0x00678460's copies (NF532-4: no new variant; evidence/SYMEQ.txt, CENSUS_MAPS.tsv: 51 sources compiled, 23 NScript
  quest rows clang-gated out (they need their own include set)).
- **Checks:** HEAD strict HEADER_POLICY -> new strict RELOCATION_MATCH PASS (final headers), no WARN; HEAD test PASS; relsym 0; vtgate 4 vftables 0 unbound;
  ??1 / ??_G CParentDefClassBase = 0x00430300 / 0x004303F0's; ppcheck same; no tracker move; land_check pre to the claim, lcrest PASS.
- **Landing:** HEADERS/ first, then the row. With runs/blur this closes the PRIORITY def13 `(debt)` line and the def14 blur / orm lines.
