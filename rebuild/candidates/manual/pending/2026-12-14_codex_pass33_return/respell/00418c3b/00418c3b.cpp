// Leaf: ?GenerateMetFilesFromLugFiles@CMainGameComponent@@SIXXZ
// Flags: /Os /GS
#define FABLE_RETAIL_SOUND_METADATA_WRITE_PASS33
#define FABLE_RETAIL_MEMORY_FILE_LIFETIME_PASS33
#define FABLE_RETAIL_CAFILE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CAFILE_NOVTABLE
#define FABLE_RETAIL_CAFILE_SPLITPATH_WIDE
#define FABLE_RETAIL_CAFILE_SCANNEXTFILE
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CMEMORYFILE
#define FABLE_RETAIL_CMEMORYFILE_DUMPTOFILE
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CSYSTEMMANAGER
#define FABLE_RETAIL_CSYSTEMMANAGER_FONTMANAGER
#define FABLE_RETAIL_MOVIE_PARSE_PASS29
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GENERATEMETFILES
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_SCOPED_PTR
#include "engine/CMemoryFile.h"
#include "engine/CBinaryFileDataWriter.h"
#include "engine/CASoundManager.h"
#include "engine/CSystemManager.h"
#include "engine/CMainGameComponent.h"

namespace NResourceDirectoryNames {
    CWideString __fastcall GetSoundDir();
}

void __fastcall CMainGameComponent::GenerateMetFilesFromLugFiles()
{
    using NResourceDirectoryNames::GetSoundDir;
    CWideString pattern = GetSoundDir() + L"*.lug";
    CAFile::CFileScanInfo scan;
    wchar_t filename[262];
    if (CAFile::StartFileScan(pattern, scan, filename)) {
        bool more;
        do {
            CWideString name;
            CWideString extension;
            {
                CWideString path(filename);
                CAFile::SplitPath(path, 0, 0, &name, &extension);
            }
            CMemoryFile file(GetSoundDir() + name + L".met", FILE_ACCESS_READ_WRITE_CREATE, 2);
            CBinaryFileDataWriter writer(&file);
            GFGetSystemManager()->GetRetailSoundManager007C()->ExtractMetaData(GetSoundDir() + name + extension, &writer);
            file.DumpToFile();
            more = CAFile::ScanNextFile(pattern, scan, filename);
        } while (more);
    }
}
