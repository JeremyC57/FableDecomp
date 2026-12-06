# runs/rs15 (agent BEH18): CThing slot 15 0x004CA930 CreateFromDef, the T3 nf374 line 2806 port, with the 0x004CC9B0 reserve respell
This run is T3 nf374's port (queue line 2806, `standin_alias port`, target 0x004CC9B0, binder 0x004CA930): close that line.
**Status: HELD on the def-lane header grant (RULINGS_NEEDED 1).** Graded, checked and ready otherwise. HEADERS/ holds whole-file copies of two
def-lane headers; DEF_LANE_REQUEST.diff is the two blocks as a unified diff against HEAD, to apply to whatever base is current.

- Self: `?CreateFromDef@CThing@@QAEXPBUCThingDef@@@Z` -> `?CreateFromDef@CThing@@MAEXABVCThingBaseDef@@@Z` (Ego_r.pdb 0x004CD160 +
  FableWin.pdb 0x01CF3810; protected virtual). Second source, read from Fable.exe: the vftable whose COL names `.?AVCThing@@` (0x01239ABC)
  has 0x004CA930 at slot 15 (0x01239AF8); CThingDeadCreature's (0x01272B04) slot 15 is 0x00835AA0.
  No reloc_bindings line binds the old self (callers reach it through the vftable), so the self changes through SELF_SYMBOLS only.
- Callee respell (TABLE_CHANGES, 1 replace): `?reserve@CComponentMap@@QAEXK@Z` (stand-in) -> the landed self of 0x004CC9B0,
  `?reserve@?$vector@U?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@V?$allocator@...@std@@QAEXI@Z` (FableWin.pdb 0x01CFAA80). The row now
  calls `Components.reserve` on CThing::Components (engine/CVectorMap.h: CVectorMap -> CArray -> std::vector; fable_containers.h
  FABLE_RETAIL_STLP_VECTOR declares reserve only). Every leaf relocation is a retail target: 0x013B8A1C PCurrentThingManager, 0x004CC9B0,
  0x013CA828 GDefStringTable, 0x009D49B0 CDefStringTable::GetString, 0x004C9D60 AddTC, 0x0099EAE0 ~CCharString.
- Made-up names dropped: CThingDef / STCDefEntry (-> CThingBaseDef::Components, CThingComponentSet::CEntry Name / Override),
  CComponentMap, and CWorld `m_loadingSavedGame` (-> CWorld::SerialisingHeroState +0x102 via FableWin ?IsSerialisingHeroState@CWorld@@QBE_NXZ,
  reached as `GetPCurrentThingManager()->GetWorld()`, FableWin ?GetWorld@CThingManager@@QAEAAVCWorld@@XZ). The kill-lock source bit is
  CThingBaseDef::StartKillLocked (+0x41 bit 2).
- **Header dependency (def lane): HEADERS/ holds two def-lane files**, engine/CSmallVector.h and engine/CThingComponentSet.h, each with one
  new add-only opt-in (HEADER_REQUESTS lines 1-2). DEF12's landed `FABLE_RETAIL_CTHINGCOMPONENTSET_ENTRIES` types Entries but leaves
  CSmallVector Start / Size protected with no const accessor, so the shared headers cannot express the `[def+3Dh]` count and `[def+39h]`
  entry reads without them. Added (declarations with bodies, no layout change): CSmallVector `FABLE_RETAIL_CSMALLVECTOR_CONST_ACCESS`
  (`long size() const`, `const T& operator[](unsigned long) const`: FableWin ?size@?$CSmallVector@VCEntry@CThingComponentSet@@$07@@QBEJXZ /
  ??A...QBEABVCEntry@CThingComponentSet@@K@Z) and CThingComponentSet `FABLE_RETAIL_CTHINGCOMPONENTSET_GETCOMPONENT` (`long GetNoComponents()
  const`, `const CEntry& GetComponent(long) const`: FableWin ?GetNoComponents@CThingComponentSet@@QBEJXZ / ?GetComponent@...QBEABVCEntry@1@J@Z;
  FableWin places both beside CThing::CreateFromDef, 0x01CF39B0 / 0x01CF39D0). One PDB set each, used as proven. CThingComponentSet.h's
  unpinned `FABLE_STATIC_ASSERT(sizeof(CEntry)==9)` moved 58 -> 65: pinned `FABLE_STATIC_ASSERT_AT(58, ...)`.
  The bases are byte-identical to HEAD 82ae6fc45c (and the main tree). If the def lane (DEF14) edits either file first, re-apply the two blocks.
- Shape notes: `CCharString name = ...Name.GetString()` (as the same TU's 0x004CA010 writes it; `= entry.Name` through the conversion leaves a
  copy-ctor + temp); GetComponent(i) is called twice (retail re-reads `[esi+39h]` after the GetString call; one `const CEntry&` held across
  the call spills the index).
- Grade (logs/vland_new.log): RELOCATION_MATCH PASS, strict headers + strict leaf, 0 WARN lines (HEAD was a local model). pk_all EQ 1 (the
  CDefString::GetString COMDAT = retail 0x00415D70) NEQ 0 NOADDR 9 (inline accessors); vtgate2 GATE2 OK (no ??_7 emitted).
- hdrcheck2 (logs/hdrcheck2.txt): CSmallVector.h default=same, every pre-existing macro =same, new macro DIFF; CThingComponentSet.h
  default=same and every macro =same (the new block sits inside `_ENTRIES`, which this run also defines). Includer proof (logs/inc_*):
  1,268 includers SAME / 0 DIFF / 0 ERR. Neither new macro is defined anywhere in the tree.
- Tracker (trksim): 0x004CA930 agree_unverified -> agree_pdb, 0x004CC9B0 split_fixable -> agree_pdb (EXPECTED_MOVES).
- Test: tests/004ca930_test.cpp (behaviour mirror of the new spelling; reserve size, def-order names, own / forced flags, type-flag gate,
  kill lock). Not in scope: 0x00835AA0 CThingDeadCreature::CreateFromDef (self QAE, PDB MAE; no binder) -- NOTES follow-up.
