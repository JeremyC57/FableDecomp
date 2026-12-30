// CUserProfileManager::Load() -- reads the game state from the file of the profile when there is one with a good signature
// Leaf: ?Load@CUserProfileManager@@QAEXXZ
// Name: all three PDBs. Retail: Fable.exe (TLC, VC7.1) @ 0x0040D350, 164 bytes.
// Callees: GetProfileDir 0x004082D0, CWideString::operator!= 0x0099B150, CAFile::PathExists 0x00999230, VerifySignature 0x00409730, the constructor of
// CDiskFileWin32 0x0099AD80, LoadGameState 0x0040BCA0, CDiskFileWin32::Close 0x0099A920. The file closes itself again in its destructor, expanded here.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_CDISKFILEWIN32_ISOPEN_INLINE
#define FABLE_RETAIL_CUSERPROFILEMANAGER_PROFILENAME_MEMBER
#define FABLE_RETAIL_CUSERPROFILEMANAGER_GETPROFILEDIR
#define FABLE_RETAIL_CUSERPROFILEMANAGER_LOAD
#include "fable_string.h"
#include "engine/CDiskFileWin32.h"
#include "engine/CUserProfileManager.h"

void CUserProfileManager::Load()
{
    CWideString path = GetProfileDir(ProfileName, false);
    if (path != L"" && CAFile::PathExists(path) && VerifySignature(path)) {
        CDiskFileWin32 file(path, FILE_ACCESS_READ, 2);
        if (file.IsOpen()) {
            LoadGameState(file);
            file.Close();
        }
    }
}
