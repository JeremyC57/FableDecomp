// GetReadingString(HWND__ *) -- read the active input method reading string.
// Leaf: ?GetReadingString@@YGXPAUHWND__@@@Z
// Flags: /O2 /Oy /W3 /Gr /GS
// Adapted from Microsoft DirectX SDK ImeUi.cpp.
// Copyright (c) Microsoft Corporation. Licensed under the MIT License.
// Changes reconstruct the older native implementation; see NAMING_EVIDENCE.md.
// Option S thin row: ImeUi.cpp is one object in Fable.exe, with file statics that most of its functions share. The unit 0x00CB48A0 holds all 34 rows of it;
//   this row includes the unit and adds no code.
#include "../src/compiled/00/cb/global_ImeUiProcessMessage_00cb48a0.cpp"
