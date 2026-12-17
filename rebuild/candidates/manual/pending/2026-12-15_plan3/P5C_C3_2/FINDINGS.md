# P5C_C3_2 findings

1. **The type split is a PDB name.** Every CGameScriptInterface Set/Get flag byte at 0x013BAE18..0x013BAE25 and 0x013833D0 / 0x013833D8
   is an Ego_d public static of CTCAIScratchpad (`?<Name>@CTCAIScratchpad@@2_NA`, type bool), the same family as the landed
   `CTCAIScratchpad::BettingActive` (NF202). The `unsigned char` spellings in the Set rows were byte-store models, not retail types.
2. **Three addresses wait on binder models (T3_ADD):**
   - 0x013BAE1B CheapHeadLooking: 0x00752930 CTCLook::SetEyesLooking defines a local `class C3DVector` (C2011 with engine/C3DVector.h).
   - 0x013BAE1C QuitTavernGame: 0x005E9C50, 0x005E9D60, 0x005EC650, 0x005EB080 (local ETCInterfaceType / CTCBase), 0x005EADC0, 0x005EAF30
     (local CCharString / CWideString vs fable_string.h), 0x005EC0F0 (CTCQuickAccessMenu.h negative-subscript size assert after the
     include). The other six binders and both accessors compile.
   - 0x013833D8 BoastingEnabled: 0x00783850 CTCBoastingCrowdControl::Startup defines local CCharString / CTCBase.
   The header already declares all three, so each closes with a source-only respell once its rows use the shared headers.
3. **Gotcha:** including `engine/CTCAIScratchpad.h` without `FABLE_RETAIL_DEF_CLASS_BASE` reaches CDefPointer.h's `#error`, and under
   wine VC7.1 cl then spins at full CPU until the timeout instead of exiting with C1189 (seen on a two-line probe file). A row compile that
   times out on a small file is probably that, not load.
