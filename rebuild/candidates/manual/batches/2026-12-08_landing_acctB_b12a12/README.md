# B12A run-12 landing, 2026-12-08 (Account B): 0x00502E90 CWorldMap::PopulateRegionWithVillagers (13,622 bytes)

RELOCATION_MATCH + test PASS under strict headers, 16 grades this run (runs 10-12). Stock flags; no inline controls. The draft's
inline_depth(0) regions are gone. REPORT_00502e90.md has the grade history.

What made it match:
- **Rewrite from FableWin.pdb's locals and scopes**, with FableWin's 27 DoErrorMessage asserts as release dead arms.
  - The dead arms supply the IL size behind VC7.1's caller-size inline penalty.
  - That penalty alone explains why CreateRelevantPersonAndUpdateStats is called out of line only at 0x00504643 and 0x005047F2.
- **CIsHouseLargerThan derives from std::binary_function** (FableWin type 0x556F1).
- **CWorldMap::PeekDefinitionManager inline.**
- **FableWin's shop block.**
- **`evil_apprentice = GFRandom(0xffffffff, World.GetWorldSeed()) % 2 != 0`.**
- **STLport opt-ins** so every called copy equals retail:
  - TREE_INSERT_UNIQUE_HINT_BODY + MAP_ORIGINAL_INSERT_BODY;
  - TREE_ERASE_BODY + TREE_POSTINC (without it VC7.1 compiles `erase(first++)` as prefix, C4620);
  - RB_GLOBAL_INCREMENT/DECREMENT_SIZE_BODY_PASS27.

Pick-any: pickany_vs_retail 51 EQ / 0 NEQ, and a call-target walk 47 EQ / 0 NEQ.
**Accepted debt:** ??_G of CIntelligentPointer<CThingAICreature> (reached only through the vtable). Retail's copy 0x004D6931 comes from an
/Os TU, and every /O2 TU that constructs that pointer emits the same /O2 copy. It has a `// Pick-any:` line.

Coordinator decisions (2026-12-08):
- **R3:** the TU defines the landed helpers 0x004FF750, 0x00502B00, 0x005029A0 and 0x005003E0 as strong functions. All four are byte-equal to
  retail, so they are booked as R3 debt (EXTRA_RULES 2026-11-27 step 3). The landed 0x004FF750 text is left as is.
- **Row-local models:** ESimBuildingProperty, ESex and CTCDNone have no shared header yet, so the row models them locally. They are a candidate
  for new shared headers.
- **A-area header:** engine/CWorldMap.h FABLE_RETAIL_CWORLDMAP_PEEKDEFINITIONMANAGER_INLINE is add-only.
  - Evidence: FableWin +0x446A / +0x44B3 / +0x44FF; retail expansions 0x00505791 / 0x005057C2 / 0x005057E5; out-of-line copy 0x004FB310.
  - Account A is told in COORDINATION_LOG.
- **Marker lines:**
  - `// Inferred:` for the four message-only asserts, spelled FABLE_RETAIL_ASSERT(!"msg") (rule of 2026-11-12);
  - `// Fidelity: scaffolding, not retail` on the RB_GLOBAL size-body opt-in (2026-11-20 size-pragma conditions met).

Header opt-ins (HEADERS_00502e90.md), all add-only, in seven headers:
- engine/CThingAICreature.h, CTCDummyVillager.h (new STAT_INLINE, FableWin COMDAT 0x01CCD970), CThingCreatureDef.h, CThingBuilding.h,
  CWorldMap.h, CTCVillage.h (PEEKVILLAGEBUILDINGS, FableWin 0x01C9F6F0), CTCBuyableHouse.h.

Names (NAME_FIXES_00502e90.tsv, queued as acctB_b12a12): 9 RELOC_NAME warnings, each a wrong landed label.
- Two PDBs: 0x00512210 SetHomeBuilding, 0x00512260 SetWorkBuilding, 0x00512350 SetSpouseCreature, 0x005122B0 SetFatherCreature, 0x00512300
  SetMotherCreature (all landed as AssignTarget_*).
- One PDB (FableWin), used as proven per the 2026-11-30 rule: 0x004AC4B0 list::push_back, 0x005143E0 list::size (landed as
  CGuiControlTreePane::SortTreeRecursively; its only callers are in this row), and 0x0051B720 the map destructor.
- 0x005131D0: the STLport instance spelling ??$random_shuffle@PAPAVCThingAICreature@@@std@@YIXPAPAVCThingAICreature@@0@Z.
  - FableWin names only the vector-iterator instance, which is T* in STLport.
  - Needs a descriptive_names.tsv line.

Includer recheck (1,147 landed rows that include the seven changed headers): 151 MATCH PASS, 994 RELOCATION_MATCH PASS, and 1 DIFFER.
The DIFFER is 0x007E2A60 CTCFineDialogue::GlobalUpdate, DIFFER(707v707), the known on-hold assert-name drift (FINDINGS_LOG 2026-11-19, GOTCHAS).
The lander regraded it in a worktree at the commit before this landing, and at its own landing commit 81e030ac59: it was already DIFFER at
both, so this landing did not cause it.
