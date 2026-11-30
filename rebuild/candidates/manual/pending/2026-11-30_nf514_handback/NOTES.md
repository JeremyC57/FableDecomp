# NF514 notes (2026-11-30)

Setup: NF513's tools/, tracker/ and hp18tools/ copied into this folder, agent paths and lock owner respelled to agentNF514 / NF514.
Base tracker run work/trk_base0 (tools/base512.sh, ns512 from today's naming_status.py): agree_pdb 31,932, rtti_identified 2,196.
LANDVERIFY_WORK is inside this folder for every compile. No header was edited and FABLE_HDR_OVERLAY was never set (item 1 needs no
header change).

## Item 1: the seven stand-in CCreatureActionBase slot selves (R513-3 step 0): SLOTS_CAB.tsv + batch C1 (4 units, 5 rows)
- Table first (SLOTS_CAB.tsv): all seven PDB spellings are in both Ego_r and FableWin; each address sits at one slot index in every
  vftable that holds it, and every holding class is CCreatureActionBase or a descendant (tools/slotdesc514.py,
  evidence/i1/SLOT_DESCENT.tsv; RHP7-10). None needs a header change: the retail branch of engine/CCreatureActionBase.h declares all
  seven with the PDB letters. Retail rel32 callers (tools/callers512.py, evidence/i1/CALLERS_SLOTS.txt): only 0x00692480 has one,
  0x008579D0 (CCombatActionBase::UpdateActionRunningTime, slot 53 of the 303 CCombatActionBase-family tables).
- HEAD screen, no locks (work/tc_screen1; evidence/i1/SCREEN1_HITS.tsv, PK_SCREEN1.tsv): the 27 text namers of the four unit members
  (and of the free stand-in names; tools/namers514.py, evidence/i1/NAMERS_U.tsv) + the three route rows. clang 59 / 60 PASS, the one
  FAIL (0x00667450's test, `_assert`) cl /Zs ZS_OK (D1); tcensus504 30 / 30 PASS. Readings:
  - nothing defines any new spelling at HEAD; the CCreatureActionBase ctor rows 0x00693B30 / 0x00693DC0 (retail-branch ??_7) bind all
    seven PDB spellings UND, and 0x008C74F0 / 0x00906380 / 0x00908A20 / 0x00908B50 (vftables) bind SetHitDirection / SetHitPosition,
    ?UpdateActionRunningTime@CCombatActionBase@@UAEXXZ and a wrong-letter public UBE spelling of slot 64 (F514-1);
  - 0x00692DB0 (EditUpdate) defines a pick-any inline copy of the binder stand-in ?UpdateActionRunningTime@CCreatureActionBase@@QAEXXZ
    (not the new name; F514-2);
  - pk_all `--leaf` (each `# leaf` line names the row's self, 30 / 30): the five unit rows 0 leaf-referenced NEQ (0x008579D0 has one
    NEQ copy, GetPItem@CCreaturePointer at 0x00A01B50, not leaf-referenced); the route rows 0x00692870 / 0x00692960 / 0x00692C80 0.
  - R512-1 recall control: rebuild/include has declarations only for the four members (CCreatureActionBase.h, CCombatActionBase.h); the
    one reloc_bindings witness of any old spelling (0x008579D0) is in the namer list.
- Units (batch C1; stop after four): U1 0x006927D0 SetHitDirection and U2 0x006927E0 SetHitPosition (flatten of the free __stdcall
  stand-ins onto the retail branch, the 0x006927F0 preamble); U3 0x006923A0 GetActionStartRunningTimeSeconds (made-up derived view ->
  the protected virtual const member, the same light preamble; slots 7 / 63 called by the header's names, RHP16-1; the manager callees
  keep their stand-ins); U4 0x00692480 UpdateActionRunningTime (retail branch + FULL_MEMBERS, the 0x00692670 preamble; slot 62 by name)
  with its caller 0x008579D0 (its local base declares the slot virtual; the qualified call binds UAE and the override's own self flips
  to its PDB ?UpdateActionRunningTime@CCombatActionBase@@UAEXXZ: two selves, R507-1). Tests unchanged (self-contained, no row include).
- Routes only (four-unit stop): 0x00692870, 0x00692960, 0x00692C80 (SLOTS_CAB.tsv unit_or_route column).
- Locks: NF514 on 0x006927D0, 0x006927E0, 0x006923A0, 0x00692480, 0x008579D0, claimed after the HEAD tests prechecked (pre_screen1);
  orig and new rows clang PASS (work/pre_C1.log).
- Gates (tools/chain511.sh C1; batches/C1/evidence):
  - vland HEAD = new: 0x006927D0 / 0x006927E0 / 0x00692480 MATCH, 0x006923A0 / 0x008579D0 RELOCATION_MATCH, both sides.
  - objgate ALL_EQ for all five under the renames (sections, relocations, DEF / UND sets, `.drectve` tokens equal).
  - Strict (r449d): the four switch / flatten rows PASS both sides; 0x008579D0 HEADER_POLICY both sides with the same 8
    SHARED_HEADER_AVAILABLE lines (RHP6-1). pk_all `--leaf` on all five new objects: 0 leaf-referenced NEQ (evidence/PK_NEW_LEAF.tsv).
  - Layout: 0x008579D0 SAME (CCombatActionBase 200 -> 200). The switch rows' class changes (made-up `_Methods` / none -> the header
    class), so tools/lay514.py compared CCreatureActionBase HEAD (flat branch) v new (retail branch): 0x00692480 sizeof 168 = 168, 23
    common named fields, 0 moved (RunningTimeSeconds +0x40 both); the flat branch's `__vftable` field at +0 becomes the real vfptr;
    0x006923A0 sizeof 168 = 168, no common named field (the light branch is opaque); 0x006927D0 / E0 had no class model at HEAD.
  - name_gate NO_WORSE 5 / 5; newname491 0 conflicts; embren505 0 derived names.
  - Callees (rgate507): differential and absolute PASS on all five; xrcheck BAD only on self entries (F512-5), the binder respell OK ->
    0x00692480. `??_7` / `??_G` definers PASS with the planted control FLAGS.
  - Definer link (stated first, evidence/deflink_expect_stated.txt; evidence at the agent level, evidence/link_C1_{def,plant}.txt):
    11 objects (the unit + the six new-spelling binders); HEAD 0 dups -> new 0 dups; the four CCreatureActionBase names and the
    CCombatActionBase UAE NOW_RESOLVED to the unit rows; the old stand-ins RESOLVED_TO_GONE; plant +1 (LNK4006 on SetHitDirection), as stated.
  - Table: TABLE_CHANGES replace ?UpdateActionRunningTime@CCreatureActionBase@@QAEXXZ -> UAE (target 0x00692480, witness 0x008579D0),
    re-derived from the new object (TABLE_DERIVED GONE + add); every other table line the rows witness REPRODUCED or is another row's
    pair (sidecar). apply_table --dry in the sandbox: replace 1, misses 0, multi-target 21 = 21. No HAND_TABLE_CHANGES.
  - Hash-keyed lists: datum_witnesses / einit_anchors / einit_thunks name none of the five rows. No catalog change, no descriptive line
    (every new name is in both sets). SELF_SYMBOLS.tsv has five replacement lines with status.
  - T3: nine column-2 lines on the unit rows (alias1, nf318, nf321, nF325, nf324), all about the self row's form; the unit answers them:
    close into T3_CLOSED (T3_PULL.tsv; land with REL for those tags). nf309 / nf290 name unit rows in reason text only (not reserved).
  - orig/ = HEAD (cmp), head/payload.json = the HEAD recheck payload (each source equal to orig/).
- Tracker dry run (expectation written first: tracker/EXPECT_C1.txt; ns512 regenerated after HP20's landing; A = tree, B = C1
  overlay): exactly the 5 expected moves, rtti_identified -> agree_pdb at 0x006923A0, 0x00692480, 0x006927D0, 0x006927E0, 0x008579D0;
  no other rec changed; 0 new splits; agree_pdb 31,934 -> 31,939, rtti_identified 2,196 -> 2,191 (batches/C1/evidence/trkcmp_C1.txt).
- **C1 is ready to land** (5 rows, 4 units). Coordinator message mid-item (HP20 landed 0x00441870 / 0x00442980 / 0x00442190 /
  0x00443080 / 0x0056FAD7 + a ??1CDrawStamina line): none is a C1 row, census row or link object; the tracker pair ran after it.

## Item 2: 0x004437C0's self (HP19 NAME_FIXES) -- batch D1, 1 row
- Coordinator message (mid item 1): @OnDie@4 is also the stand-in self of nine other drawers' DeleteData rows (0x00443520, 0x00443B00,
  0x00443500, 0x00443820, 0x004454E0, 0x00445350, 0x00443890, 0x004439C0, 0x00445370); respell only 0x004437C0, list the rest for NF515
  (FOLLOWUPS F514-4). HP20's landing touched none of D1's census rows.
- Retail references (tools/dwref514.py, callers512.py; evidence/i2/): one absolute reference, inside Reset 0x00444590 (the count block's
  DeleteFunc store), no rel32 caller. So the only binder of 0x004437C0 is 0x00444590's row, which binds its own stand-in
  ?Destroy_004437c0@@YIXPAX@Z (table line), not @OnDie@4: the old-spelling census (scoped by retail reference, R504-5) is empty and
  0x00444590 stays out of the unit (it lands as a narrowing; NF515 / F514-4).
- RHP5-9 census first (no locks): every row whose text names CDrawStatUpdates (14, tools/namers514.py, evidence/NAMERS_DSU.tsv) + the
  DSU-header includer 0x00439070 + the control 0x0043A570 (~CPlayerGui, a CPlayerGui.h includer that destroys PDrawStatUpdates and is
  not a text namer) + 0x00444590 + 0x004437C0: 18 rows. clang 32 PASS, 3 TOOLCHAIN_ONLY tests and 1 FAIL (0x0043A570's row, outside
  toolchain headers) -> cl /Zs ZS_OK for all four (D1 / RHP7-2; vland grades 0x0043A570 RELOCATION_MATCH at HEAD); tcensus504 18 / 18
  PASS. Emitters of ?DeleteData@?$CCountedPointer@VCDrawStatUpdates@NPlayerGui@@@@SIXPAX@Z: 0x0043B570, 0x00441B90, 0x00442CC0, all
  pick-any; pk_all `--leaf` (each `# leaf` the row's self) with an addrs map (DeleteData -> 0x004437C0, ??1 -> 0x00441B90, ??_G ->
  0x00442CC0): **all three EQ 23 v 23** (evidence/i2/pk/). The control defines none of the DSU names. So the self lands pick-any (RHP1-3).
- Edit (lock NF514 on 0x004437C0; HEAD test prechecked first): the landed 0x00443640 DeleteData form on HP19's shared
  NPlayerGui_CDrawStatUpdates.h (0x00441B90's preamble) with `template void FABLE_FASTCALL CCountedPointer<NPlayerGui::CDrawStatUpdates>::DeleteData(void*);`
  and a full Leaf line; catalog Module `_global` -> `CCountedPointer<NPlayerGui::CDrawStatUpdates>` (CATALOG_FIELDS, RHP6-7, as
  0x00443640). Test unchanged (a bare print).
- Gates (tools/chain511.sh D1; batches/D1/evidence):
  - vland HEAD = new: RELOCATION_MATCH PASS both sides. Strict PASS both sides (the HEAD RELOC_NAME warning on the stand-in callee goes).
  - **objgate NOT_EQ by construction (departure, RULINGS_NEEDED R514-1):** the self goes from a strong `.text` free function calling a
    UND stand-in to a pick-any COMDAT whose callee (??1CDrawStatUpdates) and its STL members are now pick-any copies in the object.
    In its place (R503-1's form): the leaf grades RELOCATION_MATCH at its own address, callee reloc_identity differential and absolute
    PASS; `.drectve` equal (/DEFAULTLIB LIBC, OLDNAMES both sides); every gained function copy pk EQ or NOADDR (21 + the leaf;
    batches/D1/evidence/pk_new/pk_004437c0.tsv): ??1CDrawStatUpdates EQ 67 at 0x00441B90 (the one leaf-referenced copy, EQ),
    ??_GCDrawStatUpdates EQ 30 at 0x00442CC0, ~vector<CEnginePrimitiveHandle> EQ 50 at 0x00440C40, ~vector<long> EQ 14 at 0x00CD2D0B,
    ??1CDrawBase and std internals NOADDR, not leaf-referenced: the same copy set HP19's 0x00442CC0 gained. Gained non-std names are all
    PDB names: DeleteData (Ego_r + FableWin), ??1CDrawStatUpdates / ??_GCDrawStatUpdates / ??1CDrawBase (FableWin, one PDB).
  - `??_7` / `??_G` definers: FAIL as read, because the object gains a pick-any ??_GCDrawStatUpdates copy (EQ 30 at its slot address,
    not leaf-referenced; no ??_7 / ??_R in the object). RHP19-1 / RHP7-3 accept an extra EQ pick-any copy; R514-1 asks for the ruling.
  - Definer link (stated first: batches/D1/evidence/deflink_expect_stated.txt; evidence/link_D1_{def,plant}.txt): 4 objects (D1 +
    0x0043B570, 0x00441B90, 0x00442CC0); HEAD 0 -> new 0 dups; @OnDie@4 RESOLVED_TO_GONE, the stand-in ?Cleanup_00441b90@T@@QAEXXZ
    GONE_UNRESOLVED; plant (work/plantD1/plant_dd.cpp, an explicit specialization: one strong non-COMDAT DeleteData) +1 LNK4006, as stated.
  - name_gate NO_WORSE; newname491 0 conflicts; layout n/a (no class at HEAD: `struct T` stand-in; the header classes are HP19's).
  - Table: none. The row witnessed no line; the new object's callee pairs are other rows' (sidecar). The binder line
    ?Destroy_004437c0@@YIXPAX@Z 004437c0 00444590 stays (narrowing). Hash-keyed lists: none name the row. T3: no line names it; HOLDS
    line (HP19 NAME_FIXES, 004437c0) is answered for the self; what remains is 0x00444590's Reset (F514-4).
  - orig/ = HEAD, head/payload.json = the HEAD recheck payload.

## Item 3: the AddToRenderList identity table (F513-2) -- IDENTITY_ADDTORENDERLIST.tsv, a table only (no locks, nothing generated)
- label_trust: both addresses MISLABELLED_FAMILY(2) (one (module, name) pair at two addresses).
- PDB names: ?AddToRenderList@CThing@@QAEXXZ is Ego_r thing.obj 44 (28 B) between GetWorld 42 / PeekWorld 43, which retail has at
  0x004C7AA0 / 0x004C7AB0 right before 0x004C7AC0 (trusted labels); FableWin thing.obj 139. At 0x008E5FB0 no set carries that name;
  FableWin's tc_physics_standard_movement.obj has 13 ApplyGravitationalForces and 14 ApplyEnvironmentalForces after
  PerformForceUpdates (Ego_r inlines both into PerformForceUpdates 241 B), and retail has 0x008E5F00 / 0x008E5FB0 in that order.
- Fold test (lengths and sha1 only; tools/fold514.py cuts bodies at the first int3 run to a 16-byte boundary because functions.tsv
  misses 0x008E5FF0 / 0x008E6010): 0x004C7AC0 26 B and 0x008E5FB0 52 B, 0 raw-equal and 0 masked-equal; control 0x0062DA90 finds 16
  masked twins.
- Callers: 0x004C7AC0 has 18 rel32 callers, 13 CTCGraphicAppearance and 5 CTCLight setters (thing components); 0x008E5FB0 (and
  0x008E5F00) have no rel32, absolute or vftable reference at all (tools/dwref514.py, control 0x006927D0 397 hits).
- Content: 0x008E5FB0 is the slot-49 test + velocity *= 1 - GetAirResistance(); 0x008E5670 (PerformForceUpdates) begins with that same
  sequence and then 0x008E5F00's gravity calls.
- **Verdict:** 0x004C7AC0 owns ?AddToRenderList@CThing@@QAEXXZ. **Route for 0x008E5FB0:** ?ApplyEnvironmentalForces@CTCPhysicsStandard@@IAEXXZ
  (FableWin only: one PDB, owner ruling, no descriptive line; content + FableWin object order as the second evidence), declared in
  engine/CTCPhysicsStandard.h under a new add-only opt-in (header lane), with a catalog relabel CThing -> CTCPhysicsStandard; its sibling
  0x008E5F00 (self ?PerformForceUpdates@CTCPhysicsStandard@@QAEXXZ, a name collision with 0x008E5670) takes
  ?ApplyGravitationalForces@CTCPhysicsStandard@@IAEXXZ in the same opt-in. No binder moves.

## After review (before hand-back)
- Coordinator message: r449d's NPlayerGui mapping went live at HEAD (1cabb4ab73). Both strict pairs regraded on both sides
  (tools/regrade514.sh; work/old/ keeps the earlier logs): C1 and D1 verdicts identical to before (C1: four PASS, 0x008579D0
  HEADER_POLICY with the same 8 lines, both sides; D1: PASS both sides, 0 SHARED_HEADER lines).
- D1 under LANDVERIFY_STRICT_LEAF=1: new RELOCATION_MATCH PASS (its own Leaf graded); HEAD reads LEAF_MISMATCH(@OnDie@4) (the HEAD row's
  short `// Leaf: OnDie`), so better, not worse. Leaf raw-equal (tools/leafraw511.py): C1 5 / 5 RAW_EQUAL, D1 RAW_EQUAL
  (batches/*/evidence/LEAF_RAW_EQUAL.tsv).
- D1 census recall: rows naming the CPlayerGui member PDrawStatUpdates (a Reset / pointer-ctor site on an incomplete class would emit a
  NEQ DeleteData copy): 9 rows (evidence/i2/NAMERS_PDSU.tsv), all already in the 18-row census. No row or test includes any C1 / D1
  row file (grep 0), so no other file regrades (R508-1).
- D1 catalog: the tracker reads the label from auto-re-candidates.tsv, so CATALOG.tsv (NF512 form) relabels 0x004437C0
  `_global::DeleteObject_004437c0` -> `CCountedPointer<NPlayerGui::CDrawStatUpdates>::DeleteData` (the 0x00443640 form); the pair was
  rerun with it applied first (D1b).
- C1 NAMER_GREP.txt written (batches/C1/evidence): the R512-1 control counts.
- 0x008579D0's test is a self-contained flat copy (it models CCreatureActionBase / CCombatActionBase locally, includes no row, binds
  no row symbol; behaviour PASS both sides): RHP11-3's second case, stays, debt by class (its local base keeps the non-virtual
  declaration).
- lint499: C1 reads FAIL only on "008579d0 self unit is 00692480", the two-self unit (R507-1 / R510-4: not a gate); the coordinator
  should confirm the lander holds 0. D1 lint OK. origcheck506: C1 and D1 0 stale (orig tests added).
- Item 3 wording: slot 48 is GetFeelsGravity and slot 49 GetFeelsAirResistance in the landed 0x008E5670 row; the slot-48 half's callees
  are 0x0063AB10 GetGroundFaceNormalAt and 0x006B0210 ApplyAcceleration (landed selves), 0x006AF620 has no landed self line.
- D1b tracker pair (HEAD after 1cabb4ab73, CATALOG.tsv first): exactly 1 changed rec, 0x004437C0 split_unknown -> split_fixable (T3 ->
  T1, catalog label relabelled), still 2 spellings (the Destroy_004437c0 binder of 0x00444590); the nine sibling @OnDie@4 rows do not
  move; 0 new splits; agree_pdb 31,934 = 31,934 (batches/D1/evidence/trkcmp_D1b.txt).
- Locks: all six released at hand-back (LOCKS.txt). work/ shrunk with clean.py (no oracle files left in hand-back dirs).
