# ondie (NFB7, PRIORITY nfb7) -- two more made-up `OnDie` selves are PDB-proven CCountedPointer<T>::DeleteData; their T destructors and Reset binders

No B address is touched (none of the 6 rows, nor 0x00AE9D50 / 0x006753B0 / 0x00675850 / 0x006FD040, is in UNMATCHED_ROWS.tsv). FABLE_ROOT wt_BEH69
at 06cb20ecd1. The third brief address, 0x00668ED0, is its own run (runs/ondiecd): its T (CThingBodyReorienter) lives in a CThing* header that
is not NFB7's (H-NFB7-1). ondie and ondiecd are independent (no shared file, header or table line).

| address | old self | new self | role |
|---|---|---|---|
| 00aecb80 | `??1CRegionConnectionRecord_00aecb80@@QAE@XZ` | `??1CParticleEmitterDatabase@NParticleEngine@@QAE@XZ` | T's destructor (Ego_r 0x00AB08C0 + FableWin 0x02EF8EB0) |
| 00aecca0 | made-up `?OnDie@@YIXPAVCTCMapwho@@@Z` | `?DeleteData@?$CCountedPointer@VCParticleEmitterDatabase@NParticleEngine@@@@SIXPAX@Z` | DeleteData (Ego_r 0x00AB0A00 + FableWin 0x02EF8C10) |
| 00aeccc0 | `?Reset@CCountedPointer_00aecca0@@QAEXPAX@Z` | `?Reset@?$CCountedPointer@VCParticleEmitterDatabase@NParticleEngine@@@@QAEXPAVCParticleEmitterDatabase@NParticleEngine@@@Z` | the binder of 0x00AECCA0 (Ego_r 0x00AB0A20 + FableWin 0x02EF7CD0) |
| 00675b10 | `??1CVectorTriple_00675b10@@QAE@XZ` | `??1CRandomAppearanceMorph@@QAE@XZ` | T's destructor (Ego_r 0x006A7B10 + FableWin 0x01FBFB20) |
| 00676720 | made-up `?OnDie@@YIXPAVCTCMapwho@@@Z` | `?DeleteData@?$CCountedPointer@VCRandomAppearanceMorph@@@@SIXPAX@Z` | DeleteData (Ego_r 0x006A7C20 + FableWin 0x01FBEB40) |
| 00676840 | `?Reset@CCountedPointer_00676720@@QAEXPAX@Z` | `?Reset@?$CCountedPointer@VCRandomAppearanceMorph@@@@QAEXPAVCRandomAppearanceMorph@@@Z` | the binder of 0x00676720 (Ego_r 0x006A86C0 + FableWin 0x01FBDAB0) |

Each DeleteData has one name per address in each PDB and calls a different destructor: not an ICF fold (as run deletedata).

## Port
- Destructors out of line through two new add-only opt-ins (declaration only):
  - engine/CParticleEmitterDatabase.h `FABLE_RETAIL_CPARTICLEEMITTERDATABASE_DTOR_DECL` (`~CParticleEmitterDatabase(); // 0x00AECB80`, before `protected:`);
  - engine/CRandomAppearanceMorph.h `FABLE_RETAIL_CRANDOMAPPEARANCEMORPH_DTOR_DECL` (`~CRandomAppearanceMorph(); // 0x00675B10`, after the PASS22 `#endif`;
    not with ..._FULL_TYPES_PASS22).
- 0x00AECB80: `NParticleEngine::CParticleEmitterDatabase::~CParticleEmitterDatabase() { }` with `FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL` (retail
  calls `__destroy_aux<pair<long,CCountedPointer<CParticleEmitter>>*>` fastcall out of line). 111 bytes exact.
- 0x00675B10: `CRandomAppearanceMorph::~CRandomAppearanceMorph() { }` with STLP_MAP + fable_map.h first, CCHARSTRING, CDEFSTRINGTABLE and the inline
  `FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL` (trivially destructible ranges vanish, the others are called). 77 bytes exact.
- 0x00AECCA0 / 0x00676720: explicit instantiation of DeleteData alone (the deletedata form). 0x00AECCC0 / 0x00676840: the 0x0069C3D0 Reset recipe
  (`template void CCountedPointer<T>::Reset(T*);`); its pick-any DeleteData COMDAT is EQ at the DeleteData row.
- Tests: new tests/00aecca0_test.cpp and tests/00676720_test.cpp (the 007f3f00_test pattern, operator delete guarded by g_dtor; pass patterns
  `OK_00aecca0` / `OK_00676720`); the other four rows keep their HEAD tests.

## Gates (evidence/)
- GRADE (runwork) new: **RELOCATION_MATCH PASS strict + non-strict, 6 rows**. GRADE_after_* (sandbox root carrying this run's selves, table and
  relabel): the same 6 PASS. The two `WARN STANDIN_LEAF` lines there come from the catalog display name (CRegionConnectionRecord_00aecb80 /
  CVectorTriple_00675b10); relabel.tsv clears them at landing (mkafter relabels only the manifest).
- RELSYM: 6 objects, 0 problems.
- pk (pk_new_*, PK_AFTER.txt): one NEQ in the run objects, 0x00675B10's pick-any `??1?$CArray@VCBodyPartMesh@CRandomAppearanceMorph@@@@QAE@XZ`
  (5 v 58 bytes at 0x006755A0). Rule 2026-11-21: not leaf-bound, bound at HEAD (witness 0x0086C4D0, a folded alias of ~vector<CBodyPartMesh>):
  **debt, queued** (DEBT.tsv / FLAGS.tsv). The same symbol is NEQ in the landed 0x00675980 object at HEAD and after (14 v 58). The
  `FABLE_RETAIL_STLP_VECTOR_DTOR_FORCEINLINE` probe made the copy EQ but moved the leaf's 0x006753B0 call onto an unbound
  `??1?$CArray@V?$CVectorMap...` spelling: not taken.
- Census carriers (PK_AFTER.txt, HEAD sources in the after root): 0x00676740's `??1CRandomAppearanceMorph@@QAE@XZ` NOADDR -> EQ at 0x00675B10;
  0x00AEBE20's 8-byte DeleteData<CParticleEmitterDatabase> copy NEQ at HEAD and after (unchanged; DEBT); 0x00668ED0 (HEAD source) loses its 2
  EQ_AMBIG OnDie and 2 NEQ ??1CTCMapwho lines; nothing new.
- CENSUS_ondie.txt: 576 landed sources, 0 CLFAIL.
- PPID_includers.txt: 653 transitive includers of the two headers all `same`; positive control: the 6 rows DIFF. HDRCHECK2: both headers CHANGED,
  default and every existing macro `=same`, the new DTOR_DECL macros DIFF (CRandomAppearanceMorph.h shows `cpp-err` for every variant alike: it
  does not preprocess standalone; the includer proof covers it).
- PPCHECK 8 same; VTGATE2 / vtmi GATE2 OK; PURITY genuine/genuine x6.
- TRACKER_ondie.txt: 7 moves (EXPECTED_MOVES.tsv). land_check pre stops at the claim (coordinator's); lcrest **PASS** with `REL=nf291`
  (T3_PULL.tsv: T3_PORT_QUEUE line 210, nf291 0x006753b0, which named 0x00675B10's local CMember_006753b0 stand-in, now gone).

## Tables
- SELF_SYMBOLS.tsv / relabel.tsv: the 6 rows.
- TABLE_CHANGES.tsv, **reloc_bindings lines deleted (8), none respelt or added**:
  `?Destroy_00676720@@YIXPAX@Z 00676720 00676840`, `?Destroy_00aecca0@@YIXPAX@Z 00aecca0 00aeccc0`, `@Mapwho_PreDie@4 00675b10 00676720`,
  `?CTCMapwho_Method@@YIXPAVCTCMapwho@@@Z 00aecb80 00aecca0`, `??1CStringKeyedTable_006fd040@@QAE@XZ 006fd040 00aecb80`,
  `?DestroyRange@@YIXPAUSNodeEntry@@0ABUSNonscalarPtrIteratorTag@@@Z 00ae9d50 00aecb80`, `??1CMember_006753b0@@QAE@XZ 006753b0 00675b10`,
  `?DestroyRange_00675850@@YIXPAUSEntry_00675b10@@0ABUSScalarTag@@@Z 00675850 00675b10`.
- T3_PULL.tsv: one line (nf291, above).

## Not done here (root NAME_FIXES.tsv / DEBT.tsv)
- 0x006753B0's self `??1CRetailVector_SBufferEntry16@@QAE@XZ` should be the ~vector<CVectorMap<...>> spelling (FableWin 0x01FBFD30, one PDB set);
  0x00675850 has no self; 0x00AE8BF0's ctor self lacks the NParticleEngine namespace; 0x006FD040 is bound as both `??1CSymbolMap@@QAE@XZ` and UAE.
- 0x00AEBE20 instantiates DeleteData<CParticleEmitterDatabase> with the destructor inline (NEQ copy at HEAD, unchanged): it could define the new
  DTOR_DECL macro.
