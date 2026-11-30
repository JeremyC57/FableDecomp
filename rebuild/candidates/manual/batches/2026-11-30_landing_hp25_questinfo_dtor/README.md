# HP25 landing, QuestInfo: 0x00443D70 `??1` + 0x00444EB0 `??_G` on engine/NPlayerGui_CDrawQuestInfo.h (no header change)

The landing's common checks are in `../2026-11-30_landing_hp25_cplayergui_ctor/README.md`.

- **The definition (RHP24-2):** engine/NPlayerGui_CDrawQuestInfo.h is the only definition of the class: real members, `sizeof == 0x5c`,
  no user destructor. CPlayerGui.h only forward-declares it. The rows land on it unchanged.
- **Rows:** the 0x004420D0 / 0x00444E90 form, plus two declarations:
  - `FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE` (retail calls clear at 0x00441140 out of line);
  - a declaration-only `template<> std::_List_base<long, std::allocator<long> >::~_List_base();` (RHP23-2; retail calls 0x0042AB73).
- **The selves:**
  - 0x00443D70 keeps `??1CDrawQuestInfo@NPlayerGui@@QAE@XZ` (Ego_r + FableWin). Its Leaf line is now the full symbol.
  - 0x00444EB0: `?VecDel@T@@QAEPAXI@Z` -> `??_GCDrawQuestInfo@NPlayerGui@@QAEPAXI@Z` (FableWin, one PDB). It relabels to module
    `NPlayerGui::CDrawQuestInfo`.
- **HP25's gates:**
  - Raw-equal 147 / 30 (the stop rule did not fire); pk 0 NEQ in both objects.
  - Strict: 0x00443D70 HEADER_POLICY -> PASS. No `??_7` is emitted.
  - Definer link 8 = 8, the control adds +1; 0 new non-CRT unresolved names.
  - The RHP20-1 scratch 0x0043B570 flips exactly the three QuestInfo copies to EQ.
- **Table:**
  - a replace of line 23978 (the `_List_base<CQuestInfoElement>` clear, to the header-nesting spelling, same target 0x00441140);
  - an add of `??1CDrawQuestInfo` at 0x00443D70, witnessed by 0x00444EB0;
  - the R495-2 re-witness line `?Cleanup_00443d70@T@@QAEXXZ 00443d70 00445370` (RHP23-1), which retires when NF520 lands 0x00445370.
