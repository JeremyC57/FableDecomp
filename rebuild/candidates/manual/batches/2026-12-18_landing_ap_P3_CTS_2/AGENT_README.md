# Kit P3_CTS_2: ~CTextSlider and its deleting destructor move onto engine/NUISystem_CTextSlider.h, and the three CTextSlider vftables take their PDB names

PLAN6 producer P3 (lane B), the rest of unit group:NUISystem::CTextSlider (queue/P3.tsv line 15) after P3_CTS_1. The hport first pass
(hport.py plan) refused every address of the unit (name_evidence_too_thin, compiler-generated ??_G, data records), so these are hand
ports under the same gates. Built on the tools patches 0dd66ec705 (leafeq with any number of callee pairs, `$L` keys through the rename
map) and 118286be86 (respell_batch --pk-debt, coordinator ruling 2026-12-18 in EXTRA_RULES 28b0214d73).
Proven and assembled by `respell_batch.py prep / build --headers --hand --pk-debt`. Kit input: `logs/P3_CTS_2.tsv`, `logs/HAND.tsv`,
`logs/PKD.tsv`. Edits: `logs/edits.patch`.
Built at 2fff7dbd6b: 4 owner rows proven (leafeq, 8 LEAFEQ lines) plus 2 Option S thin rows, 10 renames, 8 table lines, 0 left; tracker check
matches (5 moves).
Gated at 687bbb3a2c (tools 469bb5a3f2): KIT_P3_CTS_2_GATES_PASS in 369 s (logs/gate.log). vtgate2 reports the three CTextSlider vftables as
GATE2 BAD unhandled vftable form (multiple inheritance), the same kind as HEAD; VT_ACCEPT.tsv records that verdict for the four row objects
(logs/vt_<a>.expected), after a hand check against retail 0x01248A60 / 0x01248A68 / 0x01248A8C: 149 slots bound and equal, 4 slots name functions with no landed row.

## Rows
- **0x00549A00 NUISystem::CTextSlider::~CTextSlider()** (280 bytes). Was `??1CTextSlider@NUISystem@@QAE@XZ` on a row-local model whose base
  chain (CDraggableInto over CComponentInterface / CDrawableInterface / CDraggableInterface) misnamed the three vftables it stores. It now
  defines the shared header's virtual destructor (body as the landed text) with FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL (the /Gr
  out-of-line std::__destroy_aux 0x0054A1C0: without it the header form calls a cdecl copy and is 285 bytes, not 280). Leaf equal under
  five callee pairs (LEAFEQ.tsv): the three vftables (CComponentInterface -> CUIInterface, CDrawableInterface -> CObserver,
  CDraggableInterface -> CActionParam), CRetailList::clear -> std::_List_base::clear (0x005356A0), ~CDraggableInto ->
  ~CChangingStateComponent (0x0052CCF0, the PDB base destructor).
- **0x0054A440 ??_GCTextSlider@NUISystem@@UAEPAXI@Z** (30 bytes): the stand-in `?ScalarDeletingDestructor@CTextSlider@@QAEPAXI@Z` calling
  `?Dtor@CTextSlider@@QAEXXZ` is now an Option S thin row of 0x00549A00 (`#include` of its source); the TU emits the ??_G, leaf equal under
  the ~CTextSlider pair.
- **0x0054A390 / 0x0054A3A0** (the ??_E adjustor thunks, selves unchanged): they carried their own copy of the destructor and would define
  `??1CTextSlider@NUISystem@@UAE@XZ` a second time, so they become Option S thin rows of 0x00549A00 too (OPTION_S.tsv). Leaf equal; the
  only map line is the cdecl -> fastcall __destroy_aux spelling their old copy used (map-only HAND line, no table line).

## Pick-any debt (coordinator ruling 2026-12-18, EXTRA_RULES 28b0214d73)
The header form emits a pick-any `??1?$CCountedPointer@VCAction@NUISystem@@@@QAE@XZ` that only its own `.debug$F` refers to (no code
calls it). It is NEQ against the 5-byte retail 0x00429B72, absent from HEAD's 0x00549A00 / 0x0054A440 objects, and comdat_cmp IDENTICAL to
the copy the landed 0x0054A390 already emits. respell_batch --pk-debt checked all three conditions and wrote PK_DEBT.tsv (0x00549A00 and
0x0054A440, emitter 0x0054A390) and a T3_ADD.tsv `pick-any debt (copy)` line; both sources carry a `// Pick-any:` note.

## Names and evidence (DECISIONS.tsv, basis pdb)
`??1CTextSlider@NUISystem@@UAE@XZ`: Ego_r.pdb + FableWin.pdb. `??_GCTextSlider@NUISystem@@UAEPAXI@Z`: Ego_r.pdb (FableWin names the slot
??_E); one PDB set counts as proven. The three `??_7CTextSlider@NUISystem@@6B...@1@@` spellings: the Ego_d carved name set (one PDB set).
Retail slot 0 of 0x01248A8C / 0x01248A68 / 0x01248A60 = 0x0054A440 / 0x0054A390 / 0x0054A3A0. No header edit. Tests unchanged.

## Tracker moves (EXPECTED_MOVES.tsv, the build's tracker check matches)
5: 0x00549A00 split_unknown -> agree_pdb; 0x0054A440, 0x01248A60, 0x01248A68, 0x01248A8C split_fixable -> agree_pdb.
TABLE_CHANGES.tsv: 6 deletes (the three stand-in vftable spellings, ?Dtor, CRetailList::clear, ~CDraggableInto: every binder respelt), 2 adds.

## Landing
- Queue subject: land: P3_CTS_2, NUISystem::CTextSlider's destructor and deleting destructor move onto engine/NUISystem_CTextSlider.h with their PDB names and its three vftables drop the stand-in base-chain names, 6 rows, 5 tracker moves (PLAN6 kit P3_CTS_2)
- Body: ~CTextSlider 0x00549A00 now defines the shared header's virtual destructor, leaf-equal under five callee pairs; the deleting destructor 0x0054A440 and the two adjustor thunks become Option S thin rows of it. The three vftables it stores take their Ego_d names. One unreferenced CCountedPointer<CAction> destructor copy, identical to the one landed 0x0054A390 already emits, is booked as pick-any debt under the 2026-12-18 ruling. Built at 2fff7dbd6b: 0x00549A00 split_unknown -> agree_pdb, 0x0054A440 and the three vftables split_fixable -> agree_pdb.

## vtgate2: multiple-inheritance vftables (VT_ACCEPT.tsv)
vtgate2 cannot check a vftable named `@@6B<Base>@1@@` and reports GATE2 BAD for it. The kit records that verdict for its four row objects in
VT_ACCEPT.tsv (`logs/vt_<a>.expected`). Reproducible proof that the three renamed ??_7 symbols are right:

1. **Slots.** `logs/vt_mi_slots.py` (stdlib only, read-only) prints `logs/vt_mi_slots.tsv`. It reads each slot relocation of the three vftables
   in the gate's object for 0x00549A00 and compares it with the retail slot through the catalog of the gated tree (rebuild/oracles/reloc_bindings.tsv
   and self_symbols.tsv with the kit applied). Result: 149 EQ, 4 NO_ROW, no other kind. The NO_ROW slots are all in 0x01248A8C: slot 1 Update
   0x00548AF0, slot 48 ChangeState 0x00548F40, slot 67 AddActionOnSelected 0x00549970 and slot 68 AddActionOnBack 0x005498E0, functions no landed
   row defines yet. The objects of 0x0054A390, 0x0054A3A0 and 0x0054A440 give the same file byte for byte.
   Command: `python3 logs/vt_mi_slots.py <Fable.exe> <lv>/00/54/00549a00/00549a00.obj rebuild/oracles/reloc_bindings.tsv rebuild/oracles/self_symbols.tsv logs/vt_mi_slots.tsv logs/vt_mi_col.tsv`.
2. **RTTI.** Complete Object Locators read from retail at vftable-4 (`logs/vt_mi_col.tsv`, same script). Each line gives the COL, the subobject
   offset, and the base class whose mdisp equals that offset in CTextSlider's class hierarchy descriptor:
   - 0x01248A60: COL 0x0133A578, offset 0x18, CActionParam -> `6BCActionParam@1@@`
   - 0x01248A68: COL 0x0133A58C, offset 0x4, CObserver -> `6BCObserver@1@@`
   - 0x01248A8C: COL 0x0133A5E4, offset 0x0, primary chain CChangingStateComponent : CComponent : CUIInterface. Its root, CUIInterface, introduces
     the vfptr, and MSVC names the primary vftable after it -> `6BCUIInterface@1@@`. The HEAD spellings (CComponentInterface, CDrawableInterface,
     CDraggableInterface) are not in the hierarchy at all.
3. **Ego_d.** ghidra_out/egod_carved_names.tsv lines 4125-4127: `??_7CTextSlider@NUISystem@@6BCActionParam@1@@`, `...6BCObserver@1@@` and
   `...6BCUIInterface@1@@` (PUB32). The matching `??_R4` COL names are on the lines that follow.
4. **Same kind at HEAD.** HEAD's vtgate2 lines for 0x00549A00:
   `??_7CTextSlider@NUISystem@@6BCComponentInterface@1@@ BAD unhandled vftable form (multiple inheritance / not @@6B@): check by hand`,
   `??_7CTextSlider@NUISystem@@6BCDraggableInterface@1@@ BAD ...` and `??_7CTextSlider@NUISystem@@6BCDrawableInterface@1@@ BAD ...`, then `GATE2 BAD`.
   The HEAD objects of 0x0054A390 and 0x0054A3A0 already gave the new three lines (CActionParam, CObserver, CUIInterface BAD, then GATE2 BAD), so for
   them nothing changes. The HEAD object of 0x0054A440 defined no ??_7 at all (the row-local ??_G called a non-virtual Dtor), so vtgate2 had nothing
   to check and gave GATE2 OK. With the header model it now emits the same three vftables, and its verdict lines are identical to those of its
   siblings.
