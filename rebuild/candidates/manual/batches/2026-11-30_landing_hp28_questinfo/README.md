# HP28 landing (2026-11-30): the QuestInfo ctor, the Def slot selves, the Damage / HTC ctors; five header opt-ins

The hand-back is in `pending/2026-11-30_hp28_handback/`, and rulings RHP28-1..4 are in BRIEF_NF_BATCH.md.
- **Batches:** `_questinfo/` (this one), `../2026-11-30_landing_hp28_defslots/` and `../2026-11-30_landing_hp28_drawer_ctors/`.
- **Result:** 7 rows in three units plus five header changes. agree_pdb 31,997 -> 32,003.

## The units
- **questinfo** (unit 0x0064F659):
  - **0x0064F659** `NPlayerGui::CDrawQuestInfo::CDrawQuestInfo` moves to the PDB vector-of-drawers ctor, in NF517 K1's form.
  - **0x00655B33** becomes the explicit instantiation of `std::_List_base<CCountedPointer<CQuestInfoElement> >::_List_base`, in
    0x00655B4E's form. Without it, no landed row defines the callee spelling the ctor now uses. It is relabelled.
  - The vftable matches retail 0x0125A688 (2 slots). 0x00644D0E needed no port: its self is already the PDB name.
- **defslots:** 0x00431E30 `CFrontEndDef::GetSizeofClass` (FableWin only, so one PDB) and 0x0046C294 `CObjectFamilyDef::Transfer`.
  Each has its slot line, witnessed by 0x00431E40 / 0x0045851D.
- **drawer_ctors:**
  - **0x0064D3DA** CDrawDamage ctor, with **0x00655B18** (the Damage list-base ctor, in the same unit and relabelled).
  - **0x006542A4**, the HTC ctor.
  - Both ctors are on HP27's `_HP27_DECLS`, and both vftables match retail. `??_7CDrawDamage@@6B@` is replaced by the namespaced
    spelling.

## Headers (add-only, plus one assert pin)
- `engine/NPlayerGui_CDrawQuestInfo.h`:
  - `_HP28_VIRTUALS` declares the slot-0 override.
  - `_HP28_GUIMODE` types `GuiMode` as `EPlayerGuiMode` (RHP28-4). The default branch is HEAD's `unsigned char GuiMode[4]` verbatim,
    and the 0x5c size assert holds in both branches.
  - The type comes from Ego_r and the offset from retail. Ego_r puts GuiMode at +0x2C because its CDrawBase is 0x2C (a 16-byte
    vector), against retail's 0x28.
  - The enum is defined once per TU, in engine/CPlayerGui.h's two mutually exclusive branches.
- `engine/CFrontEndDef.h` and `engine/CObjectFamilyDef.h`: `_HP28_DECLS`. CObjectFamilyDef's assert is pinned to `_AT(16)`, its HEAD
  line, and that is the only removed line.
- `engine/CTBaseSingletonNoDefaultAlloc.h`: `FABLE_RETAIL_SINGLETON_INLINE_DTOR`, the inline empty virtual dtor (R522-3, for 0x0043CB60,
  NF524).
- `engine/CTCHaste.h`: `FABLE_RETAIL_CTCHASTE_HP28_GETACTIONSPEEDMULTIPLIER_CONST`. Line 74 cannot change in place add-only (RHP28-3;
  DEBT).
- **HP28's proof:** equiv_check over 444 includer rows, 0 differing.
- **The coordinator's proof:** one includer per header compiled before and after the headers, all objeq SYMS_EQUAL / SECTIONS_EQUAL:
  - 0x00654438, which reads GuiMode;
  - 0x0042EC7C;
  - 0x0074EC50;
  - 0x008CFF40;
  - 0x008CDD40.

## The coordinator's checks (`land_check.py`)
- **pre**, on all three units: holds none; staleness orig/ = HEAD; payloads fresh; HEAD graded with pk.
- **UNITS.tsv corrected:** HP28 gave each row its own unit. 0x00655B33 joins 0x0064F659 and 0x00655B18 joins 0x0064D3DA, so a hold
  cannot strand a ctor on an undefined callee.
- **Old-spelling census** for the four spellings HP28's TABLE_CHANGES drop (R522-8). Every candidate source was compiled and its
  symbols read.
  - `??0CIntelligentPointer_CThing@@QAE@PAVCThing@@@Z` -> 0x004A96F0 is still bound by 0x005C3947 and 0x004DB3DB (slot-reader leaf
    pairs) and defined by 0x00692F30. HP28's delete therefore became a HAND rewitness to 0x005C3947, and 0x004A96F0 stays at 7
    spellings.
  - `CRetailList_node0x14`, `CRetailElementList` and `??_7CDrawDamage@@6B@` have no emitter outside the run.
- **The first questinfo landing was held.** HP28's RESULTS.tsv repeated its header, and the lander kept a second section that shifted
  the new symbols. The file was cut to its first section, and `land_check pre` now checks RESULTS' shape. The rerun landed 2, held 0.
- **land:** 2 + 2 + 3 landed, 0 held. Multi-target lines 21 -> 21. TABLE_CHANGES counts equal the lander's.
- **HAND_TABLE_CHANGES applied by hand:**
  - questinfo 1 add (the slot-0 line);
  - defslots 2 adds;
  - drawer_ctors 1 rewitness.
- **Relabels** with `relabel_tab.py`: 0x00655B33 and 0x00655B18.
- **Tracker:** one run against the post-NF522 rec dump, with the 8 moves written first. Exactly those 8 moved, giving agree_pdb 32,003:
  - to agree_pdb: 0x00431E30, 0x0046C294, 0x0064D3DA, 0x0064F659, 0x006542A4 and 0x0125A5A4;
  - to agree_std: 0x00655B18 and 0x00655B33.
- **pk_all `--leaf`:**
  - questinfo: 0 leaf-referenced NEQ. One reach-only NEQ, `??1?$vector<CEnginePrimitiveHandle>` 0x00440C40, is also NEQ in HEAD's object,
    so it is debt.
  - defslots and drawer_ctors: 0 NEQ.
  - RHP28-1: the pick-any `~list<CCountedPointer<CQuestInfoElement>>` copy that references the undefined `??1?$_List_base<...>` reads
    `reach n`, so it is debt.
- **Re-witness (slot reader):** 0 missing pairs in all three units. The controls reproduce 3 of 3 (questinfo, 1 through a slot), 1 of 1
  (defslots) and 3 of 3 (drawer_ctors). The HAND lines are confirmed present in the table.
