// NUISystem::CFrontEndManager::GetProfileNames(std::vector<CWideString>& names) -- list the profiles: every sub-directory entry of the save directory (skipping "." / ".." and only while the search pattern is not a file) that holds *.bin files contributes its name once per file found
// Leaf: ?GetProfileNames@CFrontEndManager@NUISystem@@IAEXAAV?$vector@VCWideString@@V?$allocator@VCWideString@@@std@@@std@@@Z
// Flags: /GS
// Retail: Fable.exe @ 0x005955AB, 556 bytes, `ret 4`, /GS cookie (0x0139C8A8, __security_check_cookie 0x00BFE9F9) in a
// biased frame (`lea ebp,[esp-3D0h]`).
// Body: names.erase(begin, end) (0x00412450); pattern = NResourceDirectoryNames::GetSaveDir() (0x0041A540, __fastcall hidden
// result) + L"*" (operator+ 0x0099BF30); CAFile::StartFileScan / ScanNextFile (0x00999760 / 0x00999850, __fastcall) over pattern:
// fileName(data name) (0x0099B6B0); skip when fileName.ToCharString() (0x0099B2C0) ends with "." (inline length
// difference + inline strcmp) or IsPathFile(pattern) (0x00999A30); else fileName += L"\\" (0x0099B940), SplitPath(fileName,
// 0, &dir, 0, 0) (0x00997620), files = CWideString(fileName) (copy 0x0099B720) + L"*.bin" and an inner find loop whose
// every hit pushes the OUTER entry's name (SplitPath name part) with the out-of-line push_back (0x004128A0).
// Names: Ego_r.pdb CFrontEndManager member; GetSaveDir / IsPathFile / SplitPath / Find* as the landed
// CUserProfileManager::DeleteProfile (0x00407040) and CFrontendGameComponent::GetWorldNames (0x00495890) models.
// Layout: find handle 8 bytes, find data 0x20C; CCharString data block { char* Text; long Length; }.
// Shape: each loop keeps its own `found` flag assigned by ScanNextFile inside the body (the loop locals die after the
// call, `mov bl,al` before the destructor).
// NF73 (2026-11-17): ported onto the shared headers (fable_string.h CWideString / CCharString EndsWith, CAFile.h, fable_resource_directories.h,
//   stlport/fable_containers.h, engine/CFrontEndManager.h BUILDCOMPONENTS) with the Ego_d.pdb local names; binds CAFile::IsPathFile
//   (was a free IsPathFile) and the PDB ?ToCharString@CWideString@@QBE?AVCCharString@@XZ (Ego_r 0x00B02850 / FableWin 0x02F67B80; was the
//   made-up ConvertToCharString).
// Opt: size TU (`#pragma optimize("s", on)`: the biased /GS frame).
// Unit: ui_frontend_manager.obj (Ego_r.pdb and FableWin.pdb both list this function and its three callers there). Compiled from the source of 0x00596CCE, which
//   holds the four in retail's order (0x005955AB, 0x00596CCE, 0x00597006, 0x00599D5C) (Option S). The object is compiled with /GS: only this function has a buffer,
//   so only it gets a cookie.
#include "../src/compiled/00/59/NUISystemCFrontEndManager_RefreshAvailableProfiles_00596cce.cpp"
