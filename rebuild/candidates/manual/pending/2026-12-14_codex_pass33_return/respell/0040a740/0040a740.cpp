// Leaf: ?Save@CUserProfileManager@@QAEXXZ
#define FABLE_RETAIL_MEMFILE_CONSTRUCTORS_PASS33
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CAFILE_NOVTABLE
#define FABLE_RETAIL_CAFILE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CMEMORYFILE
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_PROFILE_SAVE_PASS33
#define FABLE_RETAIL_CUSERPROFILEMANAGER_PROFILENAME_MEMBER
#define FABLE_RETAIL_CUSERPROFILEMANAGER_GETPROFILEDIR
#define FABLE_RETAIL_CMEMORYFILE_DUMPTOFILE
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
