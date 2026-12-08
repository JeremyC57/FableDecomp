# 0x0078FD60 CTCDivineWrath::FrameUpdate -- MATCHED (B12B 2026-12-08, 11 grades)
What made it match (symptom -> source form): the leaf was already exact; 13 NEQ pick-any copies -> 0 by giving each companion COMDAT its
landed owner's header forms (see Progress). Final: /opt/fable_lane/w22/b1208/0078fd60/0078fd60.cpp, RELOCATION_MATCH, pk_all 52 EQ / 0 NEQ, pickany_vs_retail 37 EQ,
vt PASS (archived standalone test; its FrameUpdate body is token-identical to the row's), strict vland RELOCATION_MATCH PASS.
vland warnings left: 7 RELOC_NAME, all landed stand-in / stale spellings of STL or template instances whose copies in this object are
byte-EQ at the address: 6 in NAME_FIXES.tsv (two sources each); 00792640 map::erase: the landed self symbol equals ours, only the
label (CCreatureGroupCrowd_RemoveAt) is stale. 0x0078E5B0 may be an ICF fold of the copy ctor and the template ctor (coordinator).
No header overlay. Size-mode scaffolding used (both already in shared headers): FLASH_HIT_CTOR_OWNER_PASS30, STLP_RB_INCREMENT_SIZE_OWNER_PASS27.

# 0x0078FD60 CTCDivineWrath::FrameUpdate (B12B, 2026-12-08)
Lessons that apply:
- park50 HELD_EXACT_PRIMARY: leaf already exact; the work is the pick-any copies (pk_all.py with --row-length=9268; pickany_vs_retail misses newly bound ones).
- Every copy has a landed owner row: read its define set / pragmas / flags and bring the same header opt-ins into the row TU.
- Owner rows in /Os (0x0042/0x0045 STL, CHitParameters 0x00789238) cannot be matched by a /O2 TU without size-pragma scaffolding (EXTRA_RULES 2026-11-20).
- Retail's spell TU calls STLport non-member helpers __fastcall with visible out-of-line bodies (FABLE_STLP_OUTOFLINE_UNINIT_COPY/_FILL_N), not declaration-only.
- Compile-only context checks (row preamble + explicit instantiation, cc.py) are free; grade only the finished variant.

## Progress (10 grades)
- v1: shared headers (EPIC_SPELL_FRAME_PASS31 + NYMPH_ATTACK_PASS27) replace the local CTCDRumble/CTCNymph/CTCCreatureTintEffect/CEvent* models; SPELL_CREATURE_INFO_DEFAULT_PASS31 + SPELL_EFFECT_COPY_PASS31 fix map::operator[] 007934f0 and push_back 007935d0.
- v4: owner 00792e50/007930b0 search-tools set (ORIGINAL_ROUGHAREA, ROUGHAREA_EGOD, PEEKCELL_INLINE, CLIPAREA, C2DBoxI COPY/GETWIDTH/GETHEIGHT, *_STATTYPEFLAGS) fixes both GetAllThingsInRoughArea copies.
- v6: GETDEF_NAME_ORIGINAL_PASS26 + CDEFPOINTER_SETDYNAMICCAST_REREAD fix GetDef<CHeroAbilityDef>/<CMessageEventDef>.
- v8: FABLE_STLP_OUTOFLINE_UNINIT_COPY/_FILL_N fix _M_insert_overflow 00793370 (+ its two helpers EQ). v7 (FASTCALL_DECL, body hidden) and /Gr measured: 302 bytes, no.
- Omission control (B12B): test with body line 227 (parent_creature.FinishCurrentAction()) deleted -> vt FAIL (ctl/omit227.cpp); the unmodified test PASSes.
