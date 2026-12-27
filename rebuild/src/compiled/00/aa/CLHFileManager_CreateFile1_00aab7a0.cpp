// CLHFileManager::CreateFile1(const char* fileName) -- allocate a 0x14-byte CLHFile (operator new @ 0x00BFEA1A) and construct it from this manager and the file name (0x00ADD380); null when the allocation failed
// Leaf: ?CreateFileObject@CLHFileManager@@UAEPAVCFile@LHA@@PBD@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AAB7A0, length 48 bytes.
// Vtable 0x0129D2B4 slot 1 (labelled vfunc_1). Callees: operator new, CLHFile's constructor @ 0x00ADD380 (labelled "CPlayerGuiDef_LoadAnimationSet"). Shape: the `new` null test, `xor eax,eax`, `ret 4`.
// Naming wave 17: the constructor is c676's ??0CLHFile@@QAE@PAVCLHFileManager@@PBD@Z; the landed SFileSpec_00aab7a0 reference parameter is that
//   narrow file-name pointer (name-only: the bytes are unchanged).
// Naming (kit C_SOUNDMGR_1, 2026-12-25): the narrow form of slot 0, which has the name CreateFileObject in both PDBs (best evidence). The self was ?CreateFile1@CLHFileManager@@UAEPAVCLHFile@@PBD@Z.
#include "engine/CLHFileManager.h"

LHA::CFile* CLHFileManager::CreateFileObject(const char* fileName)
{
    return new CLHFile(this, fileName);
}
