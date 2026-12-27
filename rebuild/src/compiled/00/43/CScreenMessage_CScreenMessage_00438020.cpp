// Leaf: ??0CScreenMessage@NPlayerGui@@QAE@ABVCWideString@@JJ@Z
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb, public.
// CScreenMessage::CScreenMessage(const CWideString& text, long framesToShowFor, long numberOfCharactersShowing) -- copy the message text and timings, then count its lines (one plus every newline before the last character)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00438020, length 126 bytes (+2 int3 padding).
// PDB layout (16 bytes): CWideString Text +0x00, FramesToShowFor +0x04, NumberOfCharactersShowing +0x08,
// LinesInText +0x0C.
// Callees: CWideString::CWideString(const CWideString&) @ 0x0099B720, CWideString::ToCharString() const
// @ 0x0099B2C0 (CCharString through a hidden pointer), ~CCharString @ 0x0099EAE0, CWideString::GetLength
// @ 0x0099B220 (called on the wide string). "" = 0x0129AAF4.
// Shape: the newline scan reads the narrow characters through a pointer taken from a temporary converted copy
// that dies at the end of its full expression (retail keeps the stale pointer in ebp; VC puts the temporary in
// the dead `text` argument slot); GetLength is called again every pass and inside the test.
// Class: engine/NPlayerGui_CScreenMessage.h (Ego_r.pdb and FableWin.pdb: namespace NPlayerGui).
// Unit: written in the file of CPlayerGui::PeekGuiDef (0x00438570); both PDBs have the two functions in player_gui.obj.
#include "../src/compiled/00/43/CPlayerGui_PeekGuiDef_00438570.cpp"
