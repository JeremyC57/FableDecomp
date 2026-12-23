# K6_QUESTEL DESTRUCTOR OF CCountedPointer<CQuestInfoElement> (0043e1c0): READY, 3 rows; graded and tested 2026-12-23 (SR24)

READY TO BUILD, after no other kit. 0043e1c0 is `CCountedPointer<NPlayerGui::CDrawQuestInfo::CQuestInfoElement>::~CCountedPointer()` (FableWin.pdb; the landed callers 0064a3ed and 00655eea bind it so); the row carried the name ReleaseData. It was in SR29's K1_12.2 and B7 dropped it from kc4, because the first text for 0064a3ed changed that row's used copy of push_back (00656197, 26 bytes at HEAD and in retail, 59 with the first text). The new text of 0064a3ed keeps it: 26 bytes, byte for byte as at HEAD.

Closes by OPEN.tsv: 0043e1c0 (1).

## Rows (3)

- 0043e1c0 `<plans>/src_K6_QUESTEL/0043e1c0.cpp`: RELOCATION_MATCH; test PASS (text unchanged); self becomes `??1?$CCountedPointer@VCQuestInfoElement@CDrawQuestInfo@NPlayerGui@@@@QAE@XZ`
- 0064a3ed `<plans>/src_K6_QUESTEL/0064a3ed.cpp`: RELOCATION_MATCH; test PASS (text unchanged); self stays
- 00655eea `<plans>/src_K6_QUESTEL/00655eea.cpp`: RELOCATION_MATCH; test PASS (text unchanged); self stays

Lines table: `<plans>/K6_QUESTEL_lines.tsv` (3 self, 3 source, 3 test, 3 kind, 2 move, 1 stays_open).

## Names that stay open after this kit

- 00655eea: stays: 00647319 binds ?erase@CRetailElementList@NPlayerGui@@QAE?AUiterator@12@U312 00647357 binds ?erase@CRetailElementList@NPlayerGui@@QAE?AUiterator@12@U312 00647403 binds ?erase@CRetailElementList@NPlayerGui@@QAE?AUiterator@12@U312. the CRetailElementList callers are not part of this name's question

## The five conditions for the specialization with a body in 0064a3ed

1. `template<> inline`, so the object holds a pick-any copy.
2. The body is the one of engine/CCountedPointer.h token for token (the form without FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA), with the same callees.
3. The copy is byte for byte the home's (53 bytes; compared with the new object of 0043e1c0).
4. Marked "Fidelity: scaffolding, not retail" in the row, with the forms that failed: `extern template` (104 bytes in place of 99, the body has to be in view) and `#pragma optimize("", on)` at the end of the unit (the shared push_back 00656197 changes with it).
5. **For the README:** 0064a3ed carries this specialization. It is the only row that needs it, so it is not in a header; the home 0043e1c0 is landed under the same name by this kit.

## Checks

- lmpre: 0 new models, OK. selpick: 0 STOP, 0 LOOK. split.py: no name that is right today becomes split.
- Newly emitted copies of names with a home outside the kit (nk): none.
- Copies outside the kit: 00441140 equal. 0064f93f 0064fa77 0064fadf hold a 5-byte form (`jmp` to their own copy of ReleaseData), **unused** in all three, in their objects at HEAD under this name, unchanged by the kit. Same behaviour: one jump to the member with the same source text. Lines for DIFFCOPY_REF.tsv (home, row, symbol): 0043e1c0 with each of the three, `??1?$CCountedPointer@VCQuestInfoElement@CDrawQuestInfo@NPlayerGui@@@@QAE@XZ`.
- link_order_first.tsv: the three lines 0043e1c0 / 0064f93f, 0064fa77, 0064fadf name the function ReleaseData today; the function column becomes the destructor. order_link.py with the pairs: 0 in the wrong order.
- The test texts are unchanged.
