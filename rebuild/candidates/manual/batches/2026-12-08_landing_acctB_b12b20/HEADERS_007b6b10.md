# Header overlay for row 0x007B6B10 (b1208 run 20, B12B)
Copy of the current rebuild/include/engine/CTCCrateStack.h with one add-only section (0 lines removed).

| Header | Opt-in macro | What it adds | Evidence |
|---|---|---|---|
| engine/CTCCrateStack.h | `FABLE_RETAIL_CTCCRATESTACK_FILLSTACKS` | `class CTCVillage;` forward declaration and public `static void FABLE_FASTCALL FillStacks(const CTCVillage& tc_village, long type);` (0x007B6B10), declaration only, after RemoveNextCrate. | Ego_r.pdb / FableWin.pdb ?FillStacks@CTCCrateStack@@SIXABVCTCVillage@@J@Z (FableWin 0x026E8A00; Ego_d tc_crate_stack.obj locals tc_village, type); caller 0x005065B1. |
