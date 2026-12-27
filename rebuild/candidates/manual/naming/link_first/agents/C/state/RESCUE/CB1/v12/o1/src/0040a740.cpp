// CUserProfileManager::Save() -- writes the state of the current profile into a memory file and dumps it to the profile's file; not while a new profile is edited
// Leaf: ?Save@CUserProfileManager@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0040A740, thiscall. Names: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: GetProfileDir 0x004082D0, CWideString::operator!= 0x0099B150, CMemoryFile::CMemoryFile 0x009E97B0, SaveGameState 0x00409FD0,
// CMemoryFile::DumpToFile 0x009E9330, CMemoryFile::Close 0x009E9390, ~CWideString 0x0099B510, free 0x00BFEA14, ~CBaseClassNonCopyable 0x0099A300.
// The destructor of the memory file is expanded: class table 0x0122E0FC, Close, the path, the buffer, the base.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CMEMORYFILE
#define FABLE_RETAIL_CMEMORYFILE_DUMPTOFILE
#define FABLE_RETAIL_MEMFILE_CONSTRUCTORS_PASS33
#define FABLE_RETAIL_PROFILE_SAVE_PASS33
#define FABLE_RETAIL_CUSERPROFILEMANAGER_PROFILENAME_MEMBER
#define FABLE_RETAIL_CUSERPROFILEMANAGER_GETPROFILEDIR
#include "fable_string.h"
#include "engine/CMemoryFile.h"
#include "engine/CUserProfileManager.h"

void CUserProfileManager::Save()
{
    if (UseNewProfileValues)
        return;
    CWideString path = GetProfileDir(ProfileName, true);
    if (path != L"") {
        CMemoryFile file(path, FILE_ACCESS_CREATE, 2);
        if (file.IsOpen()) {
            SaveGameState(file);
            file.DumpToFile();
            file.Close();
        }
    }
}
