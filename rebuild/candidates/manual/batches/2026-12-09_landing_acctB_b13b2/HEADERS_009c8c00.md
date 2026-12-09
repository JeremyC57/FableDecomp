# Overlay for row 0x009C8C00 (B13B run 2)
- engine/NGameText_CDataBank.h: current rebuild/include copy (2026-12-09) + ADD-ONLY opt-in FABLE_RETAIL_NGAMETEXT_CDATABANK_NOTIFYENTRYADDED:
  - in CDataBankTextEntry: FableWin.pdb's `CDataBankTextEntry(long narrator_index)` constructor (FableWin 0x02F74390);
  - in the GETPGROUPENTRY CDataBank: TextEntryBuffer +0x1EC / GroupEntryBuffer +0x1F8 typed CArray<CDataBankTextEntry> /
    CArray<CDataBankGroupEntry> (Ego_r.pdb) in place of the 0x18-byte pad, and the protected override
    ?NotifyEntryAdded@CDataBank@NGameText@@MAEXKKABV?$CArray@D@@@Z (Ego_r.pdb + FableWin.pdb).
  Default (opt-in undefined) unchanged; no layout change (same offsets); pin_asserts.py: 0 to pin.
