# HP16 (2026-11-29) notes

## Setup
- Tree at 6e175a3cd2. work/inc_head, work/inc_new: copies of rebuild/include (diff -rq equal to the repo at copy time). work/root_head,
  work/root_new by tools/mkroot.sh (every link `ln -sfn`). Tools: HP15's copied, agentHP1x -> agentHP16 (36 files).
- tools/trk_sandbox.py: its mirror() used os.symlink; changed to `ln -sfn -t <dst> <srcs...>` (batches of 500) so every symlink is
  made with `ln -sfn` (brief rule).
- **Departure (recorded, RHP4-7):** one read-only `git -C $R log -1 --format=%h` ran in the setup call (to print the commit). The brief
  forbids every git command; not repeated.
- First repo scan after the roots lists rebuild/manifest/functions.tsv, rebuild/build_candidates.ps1, rebuild/oracles/{auto-re-candidates,
  reloc_bindings,self_symbols}.tsv: mtimes after BRIEF.md, the coordinator's landing of HP15's units; I wrote none of them.
- HEAD has HP15's hp15_ctcpl_oncreate_direct (0x007232E0's source calls the qualified CTCPhysicsBase::OnCreate(); the
  ?OnCreate@CTCPhysicsBase_Calls@@QAEXXZ table line is gone). So 0x006B0780 has 2 spellings at HEAD (its self + 0x00724010's stand-in).
- Item 1 tracker, stated before the run: 0x006B0780 split_fixable (2 spellings) -> agree_pdb (SPLIT_CLOSED, +1); 0x00724010's rec
  unchanged (self ?OnCreate@CTCPhysicsStandard@@UAEXXZ either side); 0 NEW_SPLIT.
- Item 1 definer link, stated before the run (R504-8): set = 0x006B0780 HEAD object (its Leaf ?OnCreate@CTCPhysicsBase@@UAEXXZ is the one
  symbol the unit gains, as UND) + 0x00724010 HEAD v new: 0 duplicates either side; control (+ a copy of the new 0x00724010 object):
  exactly +1, ?OnCreate@CTCPhysicsStandard@@UAEXXZ (its one strong external; the other 20 functions are pick-any). HEAD leaves
  ?BaseOnCreate@CTCPhysicsStandard@@QAEXXZ unresolved; new resolves ?OnCreate@CTCPhysicsBase@@UAEXXZ against 0x006B0780.

## Item 1 (0x00724010's BaseOnCreate): DONE (unit hp16_ctcps_oncreate, 1 row, needs HEADERS/)
- Row (rows/i1/00724010.cpp = UNITS/hp16_ctcps_oncreate/rows/; orig = HEAD, checked equal): the local CTCBase / CTCPhysicsBase models,
  the V4 slot placeholders and the BaseOnCreate stand-in dropped; FABLE_RETAIL_CTCBASE + FABLE_RETAIL_CTCPHYSICSBASE_VIRTUALS (+ GETMASS,
  + the new HP16_DECLS) defined above the first include (RHP14-4), engine/CTCPhysicsBase.h included where the local models were.
  `BaseOnCreate()` -> `CTCPhysicsBase::OnCreate()` (qualified: direct). Virtual calls by the base list's names: slot 36 EnablePhysics(false)
  (was SetUnknown36), 43 SetInteractionFlags, 52 IsImmoveable() (was InteractsWithThingsCheck; 0x00724C40 is landed as
  ?IsImmoveable@CTCPhysicsStandard@@UBE_NXZ). The local CTCPhysicsStandard declares the OnCreate override and its two own virtuals in
  order (protected UpdateOnSurface slot 97, const GetPossibleCollidedWithArea slot 98: the Ego_r / FableWin MAE / MBE spellings), then
  `_pad40[4]` (PPhysicsMeshInfo) and its HEAD fields from +0x44. Position (+0x0c) / the physics def (+0x38) are the view's flat
  Position_X / PhysicsDef_Object words, read in place by cast at each use (no helper, no local: the HEAD row reloads the def after each
  virtual call). Leaf line `OnCreate` -> `?OnCreate@CTCPhysicsStandard@@UAEXXZ` (the tracker rec's self; R507-4 / R508-5).
  GetAirResistance kept as the HEAD stand-in (?GetAirResistance@CTCPhysicsStandard@@QAEMXZ, unchanged; NAME_FIXES.tsv line for 0x006AFDE0).
- Header (HEADERS/rebuild/include/engine/CTCPhysicsBase.h, HEADERS.diff; add-only, 10 lines, 0 removed): new opt-in
  FABLE_RETAIL_CTCPHYSICSBASE_HP16_DECLS at the end of the flat class (RHP15-6): protected `class CWorldMap& GetWorldMap();` and
  `void CreatePPhysicsMeshInfo(const class CEngineGraphic& graphic);`, then `public:`. Both spellings in Ego_r + FableWin (grep -cF 1 / 1)
  and the ones the HEAD row already bound (same mangled names). Non-virtual.
- Prechecks: clang PASS HEAD row + test (evidence/i1/pre_head.log, before the lock), new row (pre_new.log).
- Grades HEAD v new (work/g_i1s, g_i1n): strict HEADER_POLICY both (11 -> 9 SHARED_HEADER_AVAILABLE lines; CTCBase + CTCPhysicsBase
  cleared, nothing added: not worse, DEBT.tsv); STRICT=0 RELOCATION_MATCH PASS both. Leaf raw-equal and masked-equal 556 v 556 B.
- Object (evidence/i1/objeq.txt, objcmp.txt): symbol sets differ by exactly UND ?BaseOnCreate@CTCPhysicsStandard@@QAEXXZ out,
  UND ?OnCreate@CTCPhysicsBase@@UAEXXZ in; every non-debug section equal except that one relocation's symbol (DISP32 at +0x93); section
  list and sizes equal (.debug$S 0xe3 -> 0xe2 only).
- pk_all --leaf=?OnCreate@CTCPhysicsStandard@@UAEXXZ (evidence/i1/pk/, `# leaf` names the self): HEAD and new identical, 20 NOADDR
  pick-any copies, 0 NEQ, 0 leaf-referenced. No R502-2 hold.
- `??_7` (evidence/i1/vt7.txt, vt_plant_slots.txt): HEAD and new define no `??_7` / `??_R` / `??_G`; planted control (the new row + an
  out-of-line ~CTCPhysicsStandard, work/vt_i1/) defines ??_7CTCPhysicsStandard@@6B@ with 99 slots (retail 0x01265F84: 0..98): slot 0
  ??_E, 4 ?OnCreate@CTCPhysicsStandard@@UAEXXZ, 36 EnablePhysics / 43 SetInteractionFlags / 52 IsImmoveable @CTCPhysicsBase (inherited
  on the local view), 97 / 98 the two PDB-spelled CTCPhysicsStandard virtuals. So the definer set is unchanged (empty) and the probe shows
  the check sees a definer.
- Callee (evidence/i1/callee.tsv, spec.json): differential: 14 pairs each side, exactly one changes (?BaseOnCreate@CTCPhysicsStandard
  -> ?OnCreate@CTCPhysicsBase, target 006b0780). Absolute: SELF at 0x006B0780 / 0x006AFE00 / 0x0063A300 / 0x00A23C40; DIFF_AT_LANDED at
  0x006AFDE0 (the unchanged GetAirResistance stand-in, HEAD debt, NAME_FIXES); NO_SELF lines unchanged from HEAD (self_symbols lags).
- Table (UNITS/hp16_ctcps_oncreate/TABLE_CHANGES.tsv): one delete (the stand-in line); the PDB pair has its line (witness 0075b2d0); the
  other 13 pairs re-derive unchanged. apply_table --dry: `{'delete': 1} misses 0`, multi-target 21 -> 21 (evidence/i1/apply_table_dry.txt).
  Hash-keyed lists: 0 lines name 00724010 (datum_witnesses / einit_anchors / einit_thunks, grep -ic).
- Definer link (evidence/i1/link): HEAD v new 0 duplicates either side, 0 added; control +1 exactly as stated
  (?OnCreate@CTCPhysicsStandard@@UAEXXZ). HEAD leaves ?BaseOnCreate@CTCPhysicsStandard@@QAEXXZ unresolved; new resolves
  ?OnCreate@CTCPhysicsBase@@UAEXXZ against 0x006B0780 (unresolved-by-name count 0).
- equiv_check (S = this folder; closure hclosure engine/CTCPhysicsBase.h = 782 rows, work/closure_i1.txt): inc_head v inc_new: 0 rows
  differ. Planted token (unconditional, inside the include guard): 767 of 782 flag; the 15 that do not (evidence/i1/equiv_noflag_why.tsv,
  cpp -H): the preprocessor never opens engine/CTCPhysicsBase.h for them (source and test): they include engine/CTCPhysicsStandard.h /
  CTCPhysicsRigidBody.h / CTCPhysicsNavigator.h, which include it only inside their retail opt-in branch the rows do not define
  (0 unexplained). 0x00724010 itself is not in the landed closure (its HEAD text never included the header); it is graded above.
  pin_asserts: 0 pinned (every assert in the header is already _AT), file unchanged. No `__asm` / `naked` / `_emit`.
- Census: no self changes and no new self; the unit gains only an UND of 0x006B0780's existing self; the HP16_DECLS spellings are the
  ones the HEAD row already bound. Old spelling scoped by type (R504-5): ?BaseOnCreate@CTCPhysicsStandard is in 0x00724010's text and its
  one table line only (the other `BaseOnCreate` hits are other classes: CTCActionUseBuyHouse and test-local models).
- Tracker (evidence/i1/trk.tsv, REPO_STABLE): SPLIT_CLOSED 1 (0x006B0780 split_fixable 2 -> 1 spelling, agree_pdb), 0 NEW_SPLIT, as
  stated. +1 agree_pdb.
- T3: nf303's 0x006B0780 line (STANDIN 1, WRONGCLASS 1; the queue still has the pre-HP15 text) is what this unit (with HP15's landed
  0x007232E0) answers: T3_CLOSED.tsv (R504-3 / RHP15-3). No T3 line names 0x00724010.
- Observation (not acted on): 0x006AFDE0's landed self is QAE, both PDB sets say ?GetAirResistance@CTCPhysicsBase@@QBEMXZ (NAME_FIXES.tsv).
- Item 2 tracker, stated before the run (catalog line 0x00437800 -> CPlayerGui::AddGuildSealMessage applied first): 0x00437800
  split_fixable 3 -> 2 spellings (NARROWED: the self joins 0x0040B790's PDB spelling; 0x008918C0's
  ?ShowGuildMasterMessage@CGameUI_Retail@@QAEXABVCCharString@@J_N@Z stays); 0x00437930 split_fixable 2 -> agree_pdb (SPLIT_CLOSED, +1);
  0x0064E0DA stays agree_pdb with one more binder (the stand-in Run_0064e0da pair was never tabled); 0 NEW_SPLIT.
- Item 2 definer link, stated before the run (R504-8): set = the text namers of the two new selves (0x0040B790 0x00437650 0x0057C2E6
  0x0057D8BE; rebuild/include names AddGuildSealMessage only in its declaration, AddMoralityChange only in my HP16_DECLS line: no inline
  body, RHP14-5) + 0x0064E0DA (its Leaf ?AddMessage@CDrawGuildSeal@... is the symbol the unit gains, UND), HEAD compiles, with the two
  unit objects HEAD v new: new adds 0 duplicates (HEAD's ?Run@T@@QAEXXZ / ?Set@T@@QAEXH@Z lines, if a namer also defines them, go);
  control (+ a copy of the new 0x00437930 object): exactly +1, ?AddMoralityChange@CPlayerGui@@QAEXJ@Z (its one strong external; the
  ??C CCountedPointer copy is pick-any).

## Item 2 (MiniMap 0x00437800 / 0x00437930): DONE (unit hp16_minimap_2, 2 rows, needs HEADERS/)
- Headers (add-only, two new opt-ins, RHP15-6; every spelling in Ego_r + FableWin, grep -cF 1 / 1):
  - engine/CPlayerGui.h: FABLE_RETAIL_CPLAYERGUI_HP16_DECLS (a new block after HP13_DECLS, not an extension of it): `void AddMoralityChange(long);`
    (Ego_r 0x0044A5D0 / FableWin 0x01A80130). AddGuildSealMessage was already declared (FABLE_RETAIL_TUTORIAL_GIVE_PASS29, defined by the row).
  - engine/NPlayerGui_CDrawGuildSeal.h: FABLE_RETAIL_NPLAYERGUI_CDRAWGUILDSEAL_HP16_DECLS inside the _PASS23 class (public):
    `void AddMessage(const CCharString&,long,bool);` (0x0064E0DA's self).
- Rows (rows/i2/; HP15's template macros):
  - 0x00437800: + FABLE_RETAIL_TUTORIAL_GIVE_PASS29, FABLE_RETAIL_STLP_QUEUE (the drawer's std::queue member, as the landed 0x0064A639),
    FABLE_RETAIL_NPLAYERGUI_CDRAWGUILDSEAL_PASS23 + HP16_DECLS, a row-local `class CEnginePrimitivePrepareInfo;` forward (the drawer's Draw
    parameter; CPlayerGui.h forwards it only under HP13_DECLS); body `PDrawGuildSeal->AddMessage(message, number, flag);` (11 B mov/jmp).
  - 0x00437930: + FABLE_RETAIL_CPLAYERGUI_HP16_DECLS; NPlayerGui::CDrawStatUpdates has no shared header, so a row-local model on
    engine/NPlayerGui_CDrawBase.h (RHP2-2): LastRenownChange +0x28, LastMoralityChange +0x2c (Ego_r names; retail offsets 4 below Ego_r's,
    as the landed ctor 0x0064E0A1 models them). The egor layout would put +0x2c at LastRenownChange: a header generated from
    struct_layouts_egor.tsv (RHP12-2) would get these offsets wrong, and 10 landed rows model the class locally; route booked (DEBT.tsv).
- Prechecks (evidence/pre_i2*.log): clang PASS: HEAD rows + tests (before the locks), new rows (0x00437800 after two fixes: the forward
  declaration and the queue opt-in).
- Grades HEAD v new: 0x00437800 strict RELOCATION_MATCH PASS both, STRICT=0 RELOCATION_MATCH PASS both; 0x00437930 strict HEADER_POLICY
  (GENERIC_STRUCT) -> MATCH PASS (better), STRICT=0 MATCH PASS both. Leaves raw-equal (11 / 16 B).
- Objects (evidence/i2/objcmp_*.txt): self DEF ?Run@T@@QAEXXZ / ?Set@T@@QAEXH@Z -> the PDB selves; 0x00437800 UND ?Run_0064e0da@Sub@@QAEXXZ
  -> ?AddMessage@CDrawGuildSeal@NPlayerGui@@QAEXABVCCharString@@J_N@Z; one pick-any ??C CCountedPointer<drawer> operator-> each (FableWin.pdb
  names, 0 / 1), pk_all --leaf: NOADDR, not leaf-referenced (RHP3-4 / R504-4); no other function. No `??_7` / `??_R` either side (vt7).
- Callee (evidence/i2/callee_*.tsv): 0x00437800: one pair, stand-in -> PDB, absolute SELF at 0x0064E0DA; 0x00437930: no relocation.
- Table: no change (UNITS/hp16_minimap_2/TABLE_CHANGES.tsv header only; apply_table --dry `{} misses 0`): the stand-in pair was never tabled
  and the PDB pair (AddMessage, 0064e0da) has its line (witness 0x0065196C). Hash-keyed lists: 0 lines (grep -ic). T3: no line names
  0x00437800 / 0x00437930 / 0x0064E0DA.
- Catalog (CATALOG.tsv): 0x00437800 auto-re name -> CPlayerGui::AddGuildSealMessage, Module _global -> CPlayerGui (RHP6-7). 0x00437930 already
  reads CPlayerGui::AddMoralityChange.
- Census (new spellings): text namers 0x0040B790 0x00437650 0x0057C2E6 0x0057D8BE; rebuild/include names the members in declarations
  only (RHP14-5). Definer link (evidence/i2/link): HEAD 0 duplicates, new 0, added 0; control +1 exactly as stated. HEAD leaves
  ?Run_0064e0da@Sub, ?AddGuildSealMessage@CPlayerGui and ?AddMoralityChange@CPlayerGui unresolved; new resolves all three.
- equiv_check (closure of CPlayerGui.h + NPlayerGui_CDrawGuildSeal.h: 209 rows): inc_head v inc_new 0 rows differ; planted tokens (one
  per edited header, inside each include guard): 209 of 209 flag. pin_asserts 0 pinned, files unchanged.
- Cross-item: cpp -H: the new 0x00724010 opens CTCPhysicsBase.h only; the two item-2 rows open CPlayerGui.h (+ the drawer header), never
  CTCPhysicsBase.h. So each item's grades stand with the full HEADERS/.
- Tracker (evidence/i2/trk.tsv, REPO_STABLE): SPLIT_NARROWED 0x00437800 3 -> 2 (left: 0x008918C0's CGameUI_Retail::ShowGuildMasterMessage
  stand-in), SPLIT_CLOSED 0x00437930 -> agree_pdb; 0 NEW_SPLIT; as stated. +1 agree_pdb.
- Twin (not done, budget): 0x00437920 is the same flat stand-in (?Set@T@@QAEXH@Z, field +0x28) and is Ego_r 0x0044A5C0 / FableWin
  0x01A800E0 ?AddRenownChange@CPlayerGui@@QAEXJ@Z by donor order (catalog label wrongly says AddMoralityChange); its binder 0x0057D8BE spells
  ?SetRenownChange_00437920@CPlayerGui@@QAEXJ@Z. Same template + one more HP16_DECLS line; a RHP10-6 twin for the next pass (HOLDS.tsv).

## Coordinator ruling received mid-pass
- RHP15-1 suspended (no one-source DESCRIPTIVE lines for one-set selves). No effect here: every self my units land (0x00437800, 0x00437930; 0x00724010 unchanged) is in Ego_r and FableWin; DESCRIPTIVE.tsv stays header-only.

## Item 3 (GetSubDef route 2, one-row pilot): MEASURED, LEAF DIFFER -> stopped (stop rule); no header made, no unit
- Pick: 0x007275C0 CTCSimpleAppearanceMorph::OnCreate (T = CTextureReplacementDef: engine/CTextureReplacementDef.h exists, so no new
  header; owner 0x007086F0, a strong `template <>` on local models; no strong GetSubDef duplicate at HEAD in this row: its stand-in is
  the address-named ?GetSubDef_007086f0@CDefClassBase@@QAE_NAAV?$CDefPointer@VCTextureReplacementDef@@@@@Z). Not 0x00582944 / 0x00757C90.
  0x006A2540 (CCarryingDef) / 0x007F1930 (CRumbleDef) need a new header; 0x008E7A00 (CSpecialEffectsDef) is the other candidate.
- Pilot text (rows/i3/007275c0.cpp): the local CDefBase / CDefPointer / CDefOut / CDefHolder / CTextureReplacementDef / CDefClassBase
  models and the noinline stand-in body dropped for FABLE_RETAIL_DEF_CLASS_BASE + engine/CDefPointer.h / CDefClassBase.h /
  CTextureReplacementDef.h (FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29) + CDefClassBase_GetSubDef.h (FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE,
  FABLE_RETAIL_CDEFINITIONMANAGER + CRESOURCELIST as the landed 0x0066BC10); `GetSubDef(&replacements)` on a
  CDefPointer<const CTextureReplacementDef>; entry.ReplacementTexture -> the header's NewTexture. Local CThing / CTCSimpleAppearanceMorph
  / blend models unchanged. clang PASS (pre_i3c.log; HEAD row + test PASS before the lock).
- Grade STRICT=0 (evidence/grade_i3_*.txt): HEAD RELOCATION_MATCH PASS -> new DIFFER (240 v 240). objcmp (evidence/objcmp_i3.txt): leaf
  not raw- or masked-equal; the TU now emits the genuine pick-any ??$GetSubDef@VCTextureReplacementDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCTextureReplacementDef@@@@@Z
  (+ the CDefPointer / SetDynamicCast / StatGetTypeName / CArray helpers) and loses the strong stand-in; ??1?$CDefPointer@VCDefClassBase@@
  body 17 -> 27 B (the retail CDefPointer's Release path).
- The difference (89 v 90 instructions, mnemonics only; no bytes): the first change is the loop bound of `for (i < Entries.size())`:
  HEAD's local CEntryArray::size() returns long (signed compares jle / jl); the header's CArray<CEntry> (std::vector) size() is unsigned:
  one extra `sar`, `test ecx,ecx`, and unsigned jbe / jb; a `lea esp` stack adjust differs once. So the first differing instruction class
  is the trip-count compare (signed -> unsigned), from the CTextureReplacementDef Entries model, not from the GetSubDef body.
- Next try (not run, stop rule): the header's own PDB accessors under FABLE_RETAIL_HERO_MODIFIER_DRAW_PASS29 (`long GetNoEntries() const`,
  `GetEntry(long)`), which give the signed long bound; then the owner 0x007086F0 joins as the header instance (R495-1).
- 0x007498E0's GetDef stand-in question (25 B v 108 B at 0x00749AC0): not answered (the pilot did not land).
- Lock 007275c0 taken for the measurement and released.

## Totals (expected tracker moves)
- Item 1 (hp16_ctcps_oncreate, 1 row): 0x006B0780 SPLIT_CLOSED -> agree_pdb (+1); nf303's 0x006B0780 T3 line closes (T3_CLOSED.tsv).
- Item 2 (hp16_minimap_2, 2 rows): 0x00437930 SPLIT_CLOSED -> agree_pdb (+1); 0x00437800 narrowed 3 -> 2 (no count change).
- Item 3: measured, held (HOLDS.tsv). 0 NEW_SPLIT in every run. Total +2 agree_pdb, one narrowed.
- Both units need HEADERS/ (three headers, add-only, 21 added lines, 0 removed: CTCPhysicsBase.h, CPlayerGui.h, NPlayerGui_CDrawGuildSeal.h).
- Hand-back checks: rebuild/include still equals work/inc_head; every UNITS/*/orig file equals the landed source / test now. The final repo
  scan lists the coordinator's landing / docs files (README.md, COVERAGE.*, landed_metrics.json, functions.tsv, build_candidates.ps1,
  the oracles incl. descriptive_names.tsv, rebuild/candidates/manual, NAMING_QUEUE_PLAN.md, HANDOFF.md); none written by me.
- Tracker runs: item 1 and item 2 each REPO_STABLE within the run pair; the repo state differed between the two pairs (the coordinator's
  landing), each pair's base taken at its own run.
- Cleaned with clean.py: work/trk sandboxes, work/inc_tok1/2. work/ keeps the grade objects, inc_head / inc_new and the roots.
- Tools added: tools/link_hp16_i1.sh, link_hp16_i2.sh, eq_i1.sh, eq_i2.sh, noflag_why.py (cpp -H reach check), vtslots.py (slot dump of a
  defined table); trk_sandbox.py patched to `ln -sfn`.

## Final checks (advisor)
- Item 2 tests: both landed tests are self-contained (only <stdio.h>; no include of the row file, no T:: use): RHP11-3 debt line, unchanged.
- Item 2 old spellings: reloc_bindings.tsv has 0 lines binding ?Run@T@@QAEXXZ at 00437800 or ?Set@T@@QAEXH@Z at 00437930; the HEAD
  link set showed no other definer of either among the namers. (0x00437920 still defines ?Set@T@@QAEXH@Z: the twin, HOLDS.tsv.)
- Item 3 diff: the whole leaf instruction diff is 9 lines (uncapped): the trip-count compare (sar / test / jbe / jb v test / jle / jl) and
  one stack adjust. The GetSubDef call, the out-pointer read-back and the release are leaf-equal, so the pilot is confounded by the
  Entries model rather than failed by the GetSubDef body (RULINGS_NEEDED HP16-3 asks for the one retry; not run).
- Holds / reservations: research HOLDS.tsv names 0x007275C0 twice (line 30 R506-4: its leaf-referenced NEQ GetSubDef_007086f0 copy; line 48:
  the HP15 GetSubDef family): both are the item-3 hold, measured, not answered; they stay. 00724010 / 00437800 / 00437930: no line.
  Codex pass 28 RESERVED.tsv: 0 hits. T3_PORT_QUEUE.tsv: 0 lines name 0x0064E0DA.
- `??_7` gate form, stated plainly: HEAD and new objects define no `??_7` / `??_R` / `??_G` (vt7, both items), plus a new-side probe with a
  planted destructor (item 1). I ran no HEAD-side probe and no dropped-override control. The probe table is the local view's (slots
  36 / 43 / 52 inherited, not retail's override names); that does not matter while neither object emits a table. Coordinator: confirm,
  as with HP15's identical-symbol argument.
- evidence/i1/link and evidence/i2/link keep the linked .dll / .map images (as HP14 / HP15 do).
- HEADERS/ layout: HEADERS/rebuild/include/engine/<file>.h, the same layout as HP15's hand-back.
