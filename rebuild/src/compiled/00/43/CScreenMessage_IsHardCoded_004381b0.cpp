// Leaf: ?IsHardCoded@CScreenMessage@NPlayerGui@@QBE_NXZ
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb, public.
// CScreenMessage::IsHardCoded() const -- true when the message text starts with the "(HC)" hard-coded marker
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004381B0, length 117 bytes (+11 int3 padding).
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0 ("(HC)" @ 0x0123172C, length -1),
// CWideString::ToCharString() const @ 0x0099B2C0 (hidden result pointer), strncmp @ 0x00BFEAF8,
// ~CCharString @ 0x0099EAE0 (temporary first, then the marker). "" = 0x0129AAF4.
// Shape: the marker (frame +4) is a named local; the converted text is the temporary OBJECT of an inline
// StartsWith(const CCharString&) member call in the return expression, so the conversion runs before the strncmp
// arguments are read, the temporary gets its own frame word (+8, live for the whole full expression) and is read through
// the returned pointer (`mov eax,[eax]`), and it dies before the marker. GetPString/GetLength are the inline null-safe
// accessors (`p == 0 ? 0 : p->len` shares the tested zero); `!strncmp(...)` returns through `neg ; sbb ; inc`.
// Class: engine/NPlayerGui_CScreenMessage.h (Ego_r.pdb and FableWin.pdb: namespace NPlayerGui).
// Unit: written in the file of CPlayerGui::PeekGuiDef (0x00438570); both PDBs have the two functions in player_gui.obj.
#include "../src/compiled/00/43/CPlayerGui_PeekGuiDef_00438570.cpp"
