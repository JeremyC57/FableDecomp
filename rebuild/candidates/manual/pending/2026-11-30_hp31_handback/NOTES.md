# HP31 notes (2026-11-30)

Folder: /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP31 (A below). Lock owner HP31.
Tools: HP30's tools/ copied (agentHP30 -> agentHP31, HP31_TOKEN_, W501_OWNER=HP31); tools/witness501s.py is byte-equal to the repo's
coordinator/witness501s.py. New: job_p1.sh / job_p1g.sh / job_p1v.sh / job_p1e.sh / job_p2.sh / job_trk31.sh / job_trk31b.sh, drectve.py.

## HEAD
Read from .git/refs/heads/FullDecomp only (no git). The coordinator's "HEAD moved" (3be1abd775, NF527 landed) arrived during orientation.
First probes ran at 7314832d32 / 7f2ac303f2; **every gate was then rerun in one final job (tools/job_final.sh, evidence/final/) at efb12c507c on
fresh include mirrors (inc_head_f / inc_new_f / inc_tok_f)**; the ref read efb12c507c at its start and end, and all three tracker runs were
REPO_STABLE. At hand-back: 22 of 22 orig files (11 rows, source + test) and the 6 base headers equal the repo (cmp); apply_table --dry rerun on
all five units; T3 line numbers re-read (unchanged). I edited none of NF527's three headers, so their new-includer proof does not arise.

## Item 1: NF527 INHERITED_ROUTING.tsv route header_queue (34 pairs)
- 9 pairs have no derived override in any PDB set (derived_override_pdb "-": 0x0054ECA0, 0x0055AD30, 0x00686900, 0x00686910, 0x006D8CA0,
  0x0073E940, 0x0073E9A0, 0x008350D0, 0x008562D0): nothing to declare; listed held in ITEM_YIELD.
- Batch A (rows that already include their engine header): CTCDoor 0x00730580 / 0x00731170 and CTCStockItem 0x007F4E80 / 0x007F4ED0 /
  0x007F5050. rtti-vtables-full: each address sits in exactly one slot of its own class's vftable (no fold).
- **Headers (add-only, HEADERS.diff):**
  - engine/CTCDoor.h `FABLE_RETAIL_CTCDOOR_HP31_DECLS` (retail branch): `virtual void OnSerialise(CPersistContext&, bool);` (slot 1),
    `virtual void OnCreate();` (slot 4). Ego_r + FableWin, both public (UAE).
  - engine/CTCStockItem.h `FABLE_RETAIL_CTCSTOCKITEM_HP31_DECLS` (retail branch): `class CTCShop;` before the class; OnCreate (4) and
    OnInitialActivate (6) public virtual, `CTCShop* GetShopTC() const;` (0x007F4FC0's landed PDB self), protected virtual OnSerialise (1,
    MAE). Ego_r + FableWin.
  - pin_asserts: 0 pinned (every assert in these headers is already FABLE_STATIC_ASSERT_AT). 0 `-` lines.
- **Rows (rows/i1):** the `_Methods` struct removed, the class from the header's retail branch (FABLE_RETAIL_CTCBASE / _DEF_CLASS_BASE
  prerequisites as the landed siblings), every other row-local model kept byte-for-byte; 0x007F4E80 reads the parent thing through the
  header's inline CTCBase::GetParentThing; 0x007F5050 calls GetShopTC (was the stand-in Check); 0x00731170 adds _OPENCLOSE for the PDB
  protected Open.
- **Gates:**
  - grade_src: all five match on the first probe; HEAD v new built sha1 equal (leaf raw-equal); objcmp: the only DEF change is the self
    (strong stand-in -> strong PDB), plus 0x007F4E80's pick-any accessor GetThing -> GetParentThing; UND changes: 0x00731170
    Open@CTCDoor_Methods -> Open@CTCDoor@@IAEX_N@Z, 0x007F5050 Check@CTCStockItem_Methods -> GetShopTC@CTCStockItem@@QBEPAVCTCShop@@XZ;
    nothing else.
  - .drectve EQUAL HEAD v new (all 7 rows, evidence/i1/drectve.txt).
  - Strict vland (root_head v root_new): 0x00730580 MATCH PASS both; 0x007F5050 RELOCATION_MATCH PASS, WARN 1 -> 0 (the RELOC_NAME stand-in
    warning gone); 0x00731170 / 0x007F4ED0 HEADER_POLICY both, WARN 1 = 1 (the kept local CPersistContext); 0x007F4E80 HEADER_POLICY both,
    WARN 4 = 4. Not worse.
  - pk_all --leaf (the full PDB leaf): 0x00730580 / 0x00731170 / 0x007F4ED0 / 0x007F5050 no copies either side. **0x007F4E80**: the
    row-local strong `??$GetSubDef@VCStockItemDef@@@CDefClassBase@@...` stand-in reads NEQ to 0x0059350C, leafref y, on BOTH sides; the new
    object is not symbol-identical, so R502-2 holds it (HOLDS / RULINGS HP31-1). Probe: a declaration-only GetSubDef grades DIFFER(79v68),
    so the stand-in body is load-bearing as HEAD's comment says.
  - Slots / ??_7: no object HEAD or new emits a ??_7 or RTTI symbol (llvm-nm), so no ??_7 changed and no RHP10-7 plant was needed. No
    emitter row takes the opt-in, so no slot pair is added (R527-1 does not arise).
  - equiv: hclosure of CTCDoor.h + CTCStockItem.h = 60 rows; real 0 differing; token (HP31_TOKEN_ in both headers) 60 of 60 flag.
  - Definer link (evidence/i1/EXPECT_link.txt stated first): set = HEAD objects of 0x00730C00 / 0x007310C0 / 0x007F4FC0 + the five HEAD v
    new: duplicates 0 -> 0, added 0; control (+ a byte copy of the new 0x00730580) added exactly 1, ?OnCreate@CTCDoor@@UAEXXZ, as stated.
    Gained-symbol census: none of the five new selves is in self_symbols or the table, and no landed source defines them (comments only).
  - Table: re-derived from the new grade pairs (evidence/i1/table_derive.txt): every pair present under another witness (Transfer<bool> /
    <long>, GetSubDef, Open@CTCDoor under 0x007310C0, GetShopTC under 0x00809270). The two lines the rows witness no longer reproduce ->
    TABLE_CHANGES deletes (Open@CTCDoor_Methods witness 0x00731170; Check@CTCStockItem_Methods witness 0x007F5050). Census: objects of
    0x00730C00 (DEF, its own self), 0x007310C0 (U the PDB Open), 0x007F4FC0 (only its PDB self); text census: only the rows' own sources and
    self-contained tests. apply_table --dry: {'delete': 1} misses 0, 21 = 21, per unit.
  - Callee check: 0x007F5050's new callee equals 0x007F4FC0's rec self (absolute and differential). 0x00731170's new callee is the PDB
    spelling 0x007310C0 already binds, but 0x00730C00's rec self is still the _Methods stand-in: held for ruling HP31-2 in its own unit.
  - Hash-keyed lists: datum_witnesses / einit_anchors / einit_thunks: grep -ic 0 for all seven addresses.
  - Tests: every HEAD test is self-contained (own class models), so none changes; no `tests/` dir in the units.

## Item 3 (HEADER_QUEUE): CMap DrawGetHeightMapSizeX / Y (HP30 "no" pair, 2 rows)
- engine/CMap.h `FABLE_RETAIL_CMAP_HP31_DECLS` right after the class head: public `virtual long DrawGetHeightMapSizeX() const;` /
  `...Y() const;` (CIDrawMap slots 1 / 2; Ego_r + FableWin ?DrawGetHeightMapSize?@CMap@@UBEJXZ). Add-only, pin 0.
- Rows 0x00827850 / 0x00827860: free __fastcall stand-ins on an untyped self -> `long CMap::DrawGetHeightMapSize?() const { return
  HeightMapSize?; }`. MATCH 7 bytes both sides, sha1 equal; objcmp: only the self; no pairs, no copies; strict MATCH PASS, 0 WARN both;
  .drectve EQUAL; no ??_7. equiv: CMap.h closure 36 rows, real 0, token 36 of 36 (the two rows' HEAD sources do not include CMap.h, so
  they are not in the closure). Link: 0 -> 0, control +1 exactly ?DrawGetHeightMapSizeX@CMap@@UBEJXZ, as stated. Table: no line witnessed
  by either row; the stand-in spellings appear in no table line and only in the rows' own sources / tests. T3 nf324 lines 2429 / 2430
  name both rows in column 2 and are answered (T3_CLOSED.tsv).

## Item 1, batch 3 (rows that grade MATCH as one-to-three-byte bodies, CMap shape): 0x0053D130 / 0x0053D140 / 0x0054DB40 / 0x007B5010
- Headers (add-only): engine/NUISystem_CMenuEntry.h `FABLE_RETAIL_CMENUENTRY_HP31_DECLS` (public OnLeftClicked / OnRightUnclicked, slots 146 /
  149, Ego_r + FableWin); engine/NUISystem_CFrontEndButton.h `FABLE_RETAIL_CFRONTENDBUTTON_HP31_DECLS` (protected OnRightUnclicked, slot 149, MAE,
  Ego_r + FableWin); engine/CTCGuard.h `FABLE_RETAIL_CTCGUARD_HP31_DECLS` (`virtual bool HasFrameUpdate() const;`, slot 8, FableWin only: one PDB,
  used as proven). pin_asserts pinned the two plain size asserts that the insertion shifted (CMenuEntry 90, CFrontEndButton): the only two `-`
  lines of HEADERS.diff (RHP29-3).
- Rows: empty bodies / `return true` on the header classes (were row-local structs / a shared stand-in `T::Get`). 0x007B5010's first probe
  failed to compile (TCI_GUARD: the header's other includers include engine/ETCInterfaceType.h first); the second, with that include, MATCH.
- Gates (final job): MATCH 1 / 1 / 1 / 3 bytes both sides, sha1 equal; objcmp only the self; no pairs, no copies, no ??_7; .drectve EQUAL;
  strict MATCH PASS both, WARN 0 = 0 (0x007B5010 3 -> 0); table: nothing witnessed; catalog 0x007B5010 `CTCGuard::vfunc_8` / Module
  `_gapscan` -> `CTCGuard::HasFrameUpdate` / CTCGuard (CATALOG.tsv, relabel.tsv).

## Final pass (all 11 rows, evidence/final/, EXPECT_final.txt stated first)
- GRADE_SUMMARY.txt: 11 of 11 HEAD v new built sha1 equal, leaf raw-equal; pk new: 0 NEQ except 0x007F4E80's HEAD-debt GetSubDef (held).
- Strict vland: no row worse; STRICT=0 for the three HEADER_POLICY rows: 0x00731170 / 0x007F4ED0 / 0x007F4E80 RELOCATION_MATCH PASS both sides.
- name_gate (lane_tools/name_gate.py) HEAD v new, every row better: 8 FAIL -> PASS; 0x00731170 4 -> 1, 0x007F4ED0 3 -> 1 (the kept local
  CPersistContext model), 0x007F4E80 7 -> 5 (ng/SUMMARY.txt).
- equiv over the closure of all six HP31 headers: 152 rows; real 0 differing; token 152 of 152 flag. None of the 11 rows' HEAD sources
  includes CMap.h / CMenuEntry.h / CFrontEndButton.h / CTCGuard.h, so those rows enter the closure only through their new sources.
- Definer link: siblings 0x00730C00 / 0x007310C0 / 0x007F4FC0 + the 11 rows HEAD v new: 0 -> 0, added 0; control (+ byte copies of the new
  0x00730580 and 0x0053D130): exactly the 2 stated NEWDUPs. (The first run of the link inside job_final lacked 0x007B5010's object and is
  superseded by job_fix5010.sh's run.)
- New-spelling census: no rebuild/include inline body names any of the eleven members (grep); none of the new selves is in self_symbols or
  the table. Hash-keyed lists: 0 hits for all 11.

## Tracker (final: base_f v u_ready v u_all at efb12c507c; evidence/final/trkdiff_ready.tsv / trkdiff_all.tsv)
- Ready (9 rows + the catalog line): agree_pdb 32,081 -> 32,090; 0x007F4FC0 SPLIT_NARROWED 4 -> 3; 0 NEW_SPLIT. With 0x00731170 (HP31-2):
  32,091 and 0x00730C00 witness change only. EXPECTED_MOVES.tsv marks the conditional lines.

## Tracker, earlier runs (base31 v u31b, both at efb12c507c, REPO_STABLE; expectations stated first in evidence/i1/EXPECT_trk.txt / EXPECT_cmap.txt)
- 0x00730580 / 0x00731170 / 0x007F4ED0 / 0x007F5050 standin -> agree_pdb; 0x00827850 / 0x00827860 rtti_identified -> agree_pdb (stated as
  standin: a statement miss on the HEAD status only); 0x007F4FC0 SPLIT_NARROWED 4 -> 3; 0x00730C00 split_fixable 2 -> 2 (its witness
  0x00731170 dropped; stated as narrowing by one: a statement miss, the self keeps the stand-in spelling); **0 NEW_SPLIT; agree_pdb
  32,081 -> 32,087** (+6, of which 0x00731170 lands only on HP31-2). The u31 run (batch A only) gave +4.

## Not reached (budget)
Item 1's other 16 PDB-named pairs; item 2 (F527-10 / F527-11, unblocked by NF527's landing); the rest of HEADER_QUEUE (ITEM_YIELD.tsv).
Survey for the next round: the item-1 rows that already include their engine header are done; the rest are row-local models (CTCTalk,
CTCSkeletalMorph, CTCCrateStack, CTCHeroAttachableAppearanceModifiers ...) or two-line forwarders (CTCCreatureModeManager, CTCBattleCharge,
CTCBurntEffect, CTCCreatureTintEffect, NUISystem CKeyRedefiner 0x00557850) whose jmp target needs an identity first.

## Which unit carries which header
- hp31_tc_overrides: CTCDoor.h + CTCStockItem.h (the opt-ins also declare the members of the two held rows 0x00731170 / 0x007F4E80;
  declarations only, harmless if those rows stay held).
- hp31_cmap_sizes: CMap.h. hp31_clickable_guard: NUISystem_CMenuEntry.h, NUISystem_CFrontEndButton.h, CTCGuard.h.
- hp31_door_onserialise / hp31_stockitem_oncreate_held: none of their own (they need hp31_tc_overrides' headers).

## Departures
None known: no git, no rm, no sleep, nothing written outside A, every grade under timeout 900, one heavy job at a time (the gcc-cpp
equiv and link steps ran inside the sequential job scripts).
