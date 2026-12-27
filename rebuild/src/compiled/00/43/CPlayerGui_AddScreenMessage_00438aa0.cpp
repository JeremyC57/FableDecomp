// Leaf: ?AddScreenMessage@CPlayerGui@@QAEXABVCWideString@@@Z
// Name: FableWin.pdb and Ego_d.pdb; the class records of Ego_r.pdb and FableWin.pdb have the function, public.
// CPlayerGui::AddScreenMessage(const CWideString& text) -- word-wrap a message into the visible screen area (left edge pushed in to the GUI def's message margin) with the def's message font, and queue it on the screen-message list with its display time (frames-per-second x the def's seconds) and reveal speed
// Naming wave 18: PDisplayManager is GPDisplayManager (?GPDisplayManager@@3PAVCDisplayManager@@A); ChatGPT pass 10 audit, raw Ego_r public.
// Names (NF223, 2026-11-22): the font comes from CFontManager::GetFont (engine/CFontManager.h; FableWin.pdb and Ego_r.pdb, 0x009E2C80); the temporary is engine/CCountedPointer.h.
//   Frames per second (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the inline static accessor GetConstantFPS().
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00438AA0, length 528 bytes, `ret 4`.
// Callees: CDisplayManager::GetVVisibleTelevisionScreenArea 0x009BECE0 (GPDisplayManager 0x013B8390, hidden result),
// the lazily loaded "PLAYER_GUI_PC" def (CCharString 0x0099EBF0, CGameDefinitionManager::Get 0x0044C6B0, GetDef<T>
// 0x0043FF30, ~CCharString 0x0099EAE0; global 0x013B878C), GFAXToVX 0x009E1DA0 (__fastcall float, the float on the stack; actual-to-virtual X `K * x / width`, Ego_r / FableWin ?GFAXToVX@@YIMM@Z, the first of GFAXToVX / GFAYToVY / GFVXToAX / GFVYToAY = 0x009E1DA0 / 0x009E1DD0 / 0x009E1E10 / 0x009E1E40), the font bank's
// GetFont 0x009E2C80 (bank 0x013B838C, CCountedPointer by hidden pointer; count-block destroy +4 and operator delete
// 0x00BFE9BC), CWideString() 0x0099AED0 / (const CWideString&) 0x0099B720 / ~CWideString 0x0099B510,
// CPlayerGui::FormatStringForArea 0x00437D10 (static __fastcall), __ftol2 0x00BFEA70, NPlayerGui::CScreenMessage ctor
// 0x00438020, malloc 0x00BFEA0E (the MSVCR71.DLL import thunk; the inlined STLport list push_back allocates its node with malloc). Global: frames per second 0x01375550.
// Layout: retail CPlayerGui ScreenMessages (STLport list, node pointer) at +0x328; CScreenMessage is 0x10 bytes (Text,
// FramesToShowFor, NumberOfCharactersShowing, LinesInText) as the landed CScreenMessage::Update 0x00438770; the GUI
// def's message margin +0x8e0, font name +0x8f8, display seconds +0x908 and characters per frame +0x90c (members of Ego_r.pdb).
// Shape: the message is a temporary passed straight to the inline push_back (retail keeps the ctor's eax as the source);
// the insert reads the old tail into a local before linking; the font counted pointer is a temporary whose dtor does not
// clear its words; the margin clamp is `if (area.TLX < margin) area.TLX = margin;`.
// Unit: written in the file of CPlayerGui::PeekGuiDef (0x00438570); both PDBs have the two functions in player_gui.obj.
#include "../src/compiled/00/43/CPlayerGui_PeekGuiDef_00438570.cpp"
