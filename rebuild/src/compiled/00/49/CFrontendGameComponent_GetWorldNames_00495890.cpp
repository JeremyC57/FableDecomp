// CFrontendGameComponent::GetWorldNames() -- debug front end mode 10: clear the world selection, list every Data\Levels\*.wld file name (no extension) into WorldNames, sort it and reset the scroll offset
// Leaf: ?GetWorldNames@CFrontendGameComponent@@AAEXXZ
// Flags: /GS
// Retail: Fable.exe @ 0x00495890, 323 bytes, plain `ret`, /GS cookie.
// Body: WorldToLoad = L"" (CWideString::operator=(const wchar_t*) 0x0099B800, L"" 0x0122D70C); WorldNames.erase(begin, end)
// (0x00412450); pattern = GetLevelsDirectory() (0x0041A060, __fastcall hidden result, L"Data\\Levels\\") + L"*.wld"
// (operator+ 0x0099BF30, literal 0x0123877C); CAFile::StartFileScan / ScanNextFile (0x00999760 / 0x00999850) loop: fileName(data
// name) (0x0099B6B0), name() (0x0099AED0), SplitPath(fileName, 0, 0, &name, 0) (0x00997620), WorldNames.push_back(name)
// (inline STLport: copy ctor 0x0099B720 or _M_insert_overflow 0x00412330); sort(begin, end, less) (0x004977D0, LTCG
// __fastcall); WorldNamesOffset = 0.
// Names: the manifest's CBrushLibraryDialog::FillInListBox / PopulateProfiles labels are stale (GetWorldNames is the
// Ego_r.pdb member; it fills the mode-10 world list); 0x0041A060 builds L"Data\\Levels\\" (labelled
// CUserProfileManager::GetAutoSaveFileName, wrong).
// Layout: retail CFrontendGameComponent WorldNames +0x1E30, WorldNamesOffset +0x1E3C, WorldToLoad +0x1E40 (Ego_r.pdb
// +0x1E38/+0x1E48/+0x1E4C less the STLport vector shrink); find handle 8 bytes, find data 0x20C (as the landed
// CMainGameComponent::GenerateMetFilesFromLugFiles 0x00418C3B).
// Opt: /O2 (16-aligned entry).
#include "fable_compiler.h"
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CFRONTENDGAMECOMPONENT_CTOR_DTOR
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CAFILE_SPLITPATH_WIDE
#define FABLE_RETAIL_CAFILE_SCANNEXTFILE
#define FABLE_RETAIL_NRESOURCEDIRECTORYNAMES_LEVELDIR
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "fable_resource_directories.h"
#include "engine/CAFile.h"
#include "engine/CTexture.h"
#include "engine/CGameComponent.h"
#include "engine/CFrontendGameComponent.h"
#include "engine/NGameComponentHelpers_CCaseInsensitiveStringCompare.h"

void CFrontendGameComponent::GetWorldNames()
{
    WorldToLoad = (const unsigned short*)L"";
    WorldNames.clear();
    CWideString pattern = NResourceDirectoryNames::GetLevelDir() + (const unsigned short*)L"*.wld";
    CAFile::CFileScanInfo handle;
    unsigned short file_name[262];
    if (CAFile::StartFileScan(pattern, handle, file_name)) {
        do {
            CWideString path(file_name);
            CWideString name;
            CAFile::SplitPath(path, 0, 0, &name, 0);
            WorldNames.push_back(name);
        } while (CAFile::ScanNextFile(pattern, handle, file_name));
    }
    std::sort(WorldNames.begin(), WorldNames.end(), NGameComponentHelpers::CCaseInsensitiveStringCompare());
    WorldNamesOffset = 0;
}
