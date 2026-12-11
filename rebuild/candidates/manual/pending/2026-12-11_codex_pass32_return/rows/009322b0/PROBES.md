# CThingBuilding intelligent-pointer comparison

The compiler emits 19 bytes, ending with the return at 009322C2. Thirteen INT3 bytes separate the function from the following STLport median at 009322D0. The call at 009322B3 resolves to CBaseIntelligentPointer::GetPItem at 00A01B50. It compares the returned object with the raw pointer saved from EDX.

FableWin's ai_state_group_minion_react_to_criminal.obj explicitly defines this overload at 02B5CB40. The second argument is const CBaseObject*, confirmed by the PDB procedure name, the debug comparison, the non-null EDX operand in retail, and the inlined comparison in the neighboring Update. The pointer/int overload has a different debug procedure and discards its int argument.

The source instantiates the existing shared-header operator. All 19 resolved bytes match. No additional functions or vtables require bindings. The /Od standalone and independently linked /O2 tests cover the nine combinations of null, identical, and different objects, including the receiver of every GetPItem call.
