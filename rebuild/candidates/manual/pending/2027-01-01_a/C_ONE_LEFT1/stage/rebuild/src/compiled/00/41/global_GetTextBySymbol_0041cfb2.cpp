// _global::GetTextBySymbol(const CCharString& symbol) -- the game text for a symbol: the main game component's text bank first, then the front-end one, each only when it returns a non-empty text; else the symbol itself as wide text
// Shape (retry1): a same-TU `static __declspec(noinline) __stdcall` next to its only caller NUISystem::CManager::ShowErrorMessage
//   0x0041DB84: VC7.1 /O2 then gives it retail's private convention (the CWideString result pointer in
//   edi, `mov eax,edi ; ret 4`), so the parked "link-time custom convention" gap is disproved. Retail: Fable.exe @ 0x0041CFB2, 138
//   bytes, ebp frame. Callees: NGameText::CDataBank::GetTextBySymbol 0x009C95E0, CWideString operator!=
//   0x0099B0F0 / copy ctor 0x0099B720 / dtor 0x0099B510, CWideString::CreateFromCharString 0x0099B6A0. Globals: CMainGameComponent::Get()
//   0x013B86A0 (Ego_r CMainGameComponent::PTextBank +0x14), g_pFrontEndGame 0x013B871C (+0x60), CWideString::NullString 0x013BCA24.
// Leaf: ?GetTextBySymbol@@YG?AVCWideString@@ABVCCharString@@@Z
// Flags: /O2 /Oy /W3 /O1 /Oy-
// Option S thin row: the unit is the row of its only caller, ShowErrorMessage 0x0041DB84; GetTextBySymbol is a static function there.
#include "../src/compiled/00/41/NUISystemCManager_ShowErrorMessage_0041db84.cpp"
