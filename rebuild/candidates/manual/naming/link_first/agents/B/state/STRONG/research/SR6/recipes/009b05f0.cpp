// Leaf: ?CheckDependencies@CDefinitionManager@@IAEXABV?$vector@VCWideString@@V?$allocator@VCWideString@@@std@@@std@@@Z
#define FABLE_RETAIL_CDEFINITIONMANAGER_COMPILE_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER_STARTUP_SETTERS
#define FABLE_RETAIL_CDEFINITIONMANAGER_COMPILEDDEFDIR
#define FABLE_RETAIL_CAFILE_SPLITPATH_WIDE
#define FABLE_RETAIL_CCHARSTRING_GETASLOWERCASE
#define FABLE_RETAIL_CAFILE_INSTALLERPATHS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_COMPILE
#define FABLE_RETAIL_CDEFINITIONMANAGER_PATHLISTS
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CAFILE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_CDISKFILEWIN32_DEFAULTCTOR
#define FABLE_RETAIL_CBANKFILE_UPDATE_PASS27
#define FABLE_RETAIL_CRC32TAB_PASS29
#define FABLE_RETAIL_CCRC_CALC_BODY
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CVECTORMAP_INSERT
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CDefinitionManager.h"
#include "engine/CAFile.h"
#include "engine/CCRC.h"
#include "engine/CVectorMap.h"
#include "engine/CChecksumCacheFile.h"
void CDefinitionManager::CheckDependencies(const std::vector<CWideString>& paths)
{
    DependencyCheckCRC = 0;
    if (!g_bCheckDefDependencies)
        return;
    CWideString drive;
    CWideString directory;
    CWideString name;
    CAFile::SplitPath(CompiledFileName, &drive, &directory, &name, 0);
    CWideString checksumPath = drive + directory + name + L".cks";
    CChecksumCacheFile checksums(0x10000);
    checksums.Open(checksumPath);
    CVectorMap<CCharString, unsigned long> files;
    for (std::vector<CWideString>::const_iterator path = paths.begin(); path != paths.end(); ++path) {
        CWideString fileName;
        CAFile::CFileScanInfo scan;
        if (CAFile::StartFileScan(*path, scan, fileName)) {
            do {
                files.Insert(fileName.ToCharString().GetAsLowerCase(), checksums.GetChecksum(fileName));
            } while (CAFile::ScanNextFile(*path, scan, fileName));
        }
    }
    files.Update();
    DependencyCheckCRC = 0;
    for (unsigned long i = 0; i < files.size(); ++i) {
        unsigned long checksum = files[i].second;
        DependencyCheckCRC = CCRC::Calc(DependencyCheckCRC, &checksum, sizeof(checksum));
    }
}
