# runs/tbd (agent DEF12, 2026-12-06): 0x006772D0 CThingBaseDef::CThingBaseDef port (pdcbG's last ??_GCParentDefClassBase emitter)

land_scripted run dir, 1 row, worktree wt_DEF12 f1e75861cb. No name, table line or catalog change; two add-only header opt-ins (ruling 1 grant).

- **Why:** ruling 1 (def11_b1 record): DEF11's 657-source census found 0x006772D0 the last landed object with a different
  `??_GCParentDefClassBase@@UAEPAXI@Z` copy (fd539db3b0c2, 20 insns: its row-local user-declared ~CParentDefClassBase stores ??_7CParentDefClassBase).
- **Form (R522-7 PORT):** the row-local CDefClassBase / CParentDefClassBase / CSmallVector / CThingComponentSet / CThingBaseDef hierarchy replaced by the
  shared engine/CThingBaseDef.h (FABLE_RETAIL_CTHINGBASEDEF + its landed opt-ins _COMPONENTS / _CTOR_DECL / _DEFAULTSCRIPT / _HP29_DECLS / _DEF_OVERRIDES,
  CThingCreatureDef's TRANSFER_PASS24 for Transfer, as the landed CThingBaseDef::Alloc 0x0044C0F0) over CParentDefClassBase.h with
  FABLE_RETAIL_CPARENTDEFCLASSBASE (R1) and the inline base ctors (the CEngineVideoOptionsDef::Alloc 0x00434540 define set). Initialiser list unchanged.
- **Headers (HEADERS/, add-only):**
  - engine/CThingComponentSet.h `FABLE_RETAIL_CTHINGCOMPONENTSET_ENTRIES`: Entries typed CSmallVector<CThingComponentSet::CEntry,8> (Ego_r.pdb), CEntry
    complete (Ego_r.pdb Name / DriverType / Override, packed sizeof 9; its two user-declared ctors declared only), CThingComponentSet's ctor implicit
    (Ego_r + FableWin: compiler-generated) so it inlines `Start(0), Size(0)` = retail `mov [esi+39h],eax ; mov [esi+3Dh],al`. Entries stays public
    (the existing offsetof assert; PDB: private). `#error` if CSmallVector.h was included earlier without the schar opt-in.
  - engine/CSmallVector.h `FABLE_RETAIL_CSMALLVECTOR_SCHAR_SIZE`: Size `signed char` (Ego_r.pdb: every N=8 instantiation is schar, N=32 int); TU-wide.
  - hdrcheck2: both CHANGED, default=same and every pre-existing macro =same (new macros DIFF, as opt-ins); two asserts pinned (FABLE_STATIC_ASSERT_AT).
  - Transitive includer proof (evidence/PP_INCLUDERS.txt, gen/ppinc_all.sh: closure over rebuild/include, rows from rebuild/src + rebuild/tests, clang -E
    worktree v overlay): CSmallVector.h 3 includer rows 0 differ; CThingComponentSet.h 42 headers in closure, 1,440 rows, 0 differ.
- **Checks (evidence/):** HEAD strict HEADER_POLICY (7 SHARED_HEADER_AVAILABLE) -> new strict (headers + leaf) RELOCATION_MATCH PASS, no WARN; HEAD test
  unchanged (self-contained model) PASS; pk_all HEAD 0 NEQ / new 0 NEQ; relsym 0 problems; vtgate 4 vftables, 85 slots, 0 unbound; stale same; tracker
  sandbox no move; land_check pre stops only at the claim stage, gen/lcrest.py ran the rest: PASS.
- **COMDATs in the new object (symeq.py):** ??_GCParentDefClassBase 954b80ceb747 (19 = owner 0x00430370 = retail 0x004303F0); ??1CParentDefClassBase
  f476d3e250ae (12 = 0x00430300's; was b9c1042d09c6, 13); ??_GCThingBaseDef@@UAEPAXI@Z be74a5ad33ac, 14 insns, retail 0x00677360's shape (call
  ~CThingComponentSet 0x00450BA0, call ~CParentDefClassBase 0x00430300, delete): that name is not bound (0x00677360 is landed as the free stand-in
  ?CThingBaseDef_CompositeScalarDeletingDestructor), so no pick-any now; this object is a ready witness when 0x00677360 takes its PDB spelling.
  New unbound COMDATs: ??0CThingComponentSet@@QAE@XZ, ??0/??1?$CSmallVector@VCEntry@CThingComponentSet@@$07@@QAE@XZ (no table line names them).
- **Tables:** the three lines witnessed by 0x006772D0 (??_7CThingBaseDef 0x0125B664, ?Copy 0x00677390, ?GetSizeofClass 0x00677350) are still referenced.
- **Landing:** HEADERS/ first (engine/CSmallVector.h, engine/CThingComponentSet.h), then the row. Independent of other runs; pdcbG lands after it.
