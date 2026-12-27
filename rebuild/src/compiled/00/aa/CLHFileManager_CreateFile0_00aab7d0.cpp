// CLHFileManager::CreateFile0(const unsigned short* fileName) -- allocate a 0x14-byte CLHFile (operator new @ 0x00BFEA1A) and construct it from this manager and the file name (0x00ADD4A0); null when the allocation failed
// Leaf: ?CreateFileObject@CLHFileManager@@UAEPAVCFile@LHA@@PBG@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AAB7D0, length 40 bytes.
// Vtable 0x0129D2B4 slot 0 (labelled vfunc_0). Callees: operator new, CLHFile's constructor @ 0x00ADD4A0 (labelled "PlayerGuiDef_ctor"). Shape: the `new` null test, `xor eax,eax`, `ret 4`.
// Naming wave 17: the constructor is c676's ??0CLHFile@@QAE@PAVCLHFileManager@@PBG@Z; the landed SFileSpec_00aab7d0 reference parameter is that
//   wide file-name pointer (name-only: the bytes are unchanged).
// Naming (kit C_SOUNDMGR_1, 2026-12-25): slot 0 of LHA::CFileManager in Ego_r.pdb and FableWin.pdb. The self was ?CreateFile0@CLHFileManager@@UAEPAVCLHFile@@PBG@Z.
#include "engine/CLHFileManager.h"

LHA::CFile* CLHFileManager::CreateFileObject(const unsigned short* fileName)
{
    return new CLHFile(this, fileName);
}
