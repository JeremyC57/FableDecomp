// SendControlKeys(unsigned int vk, unsigned int num) -- DXUT ImeUi.cpp: send `num` WM_KEYDOWNs of vk to the current window, then one WM_KEYUP
// Shape: a file static of ImeUi.cpp; VC7.1 picks the private register convention of Fable.exe itself. SendControlKeys: num in EAX, vk in EDI; CancelCompString (also in the TU) is its caller.
// Leaf: ?SendControlKeys@@YIXII@Z
// Flags: /O2 /Oy /W3 /Gr /GS
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CB26B0, 83 bytes. File-static in ImeUi.cpp (FableWin.pdb
// "SendControlKeys"); callers 0x00CB273E / 0x00CB27C4 / 0x00CB27DC (CancelCompString) and 0x00CB4CA9. The manifest
// label "ImeUi_SendCompositionEvents" is descriptive.
// Shape: the DXUT body with the inline SendKeyMsg of this SDK drop (lParam 0); the `= false` stores inside the loop
// are dead and only the last one survives.
// Option S thin row: ImeUi.cpp is one object in Fable.exe, with file statics that most of its functions share. The unit 0x00CB48A0 holds all 34 rows of it;
//   this row includes the unit and adds no code.
#include "../src/compiled/00/cb/global_ImeUiProcessMessage_00cb48a0.cpp"
