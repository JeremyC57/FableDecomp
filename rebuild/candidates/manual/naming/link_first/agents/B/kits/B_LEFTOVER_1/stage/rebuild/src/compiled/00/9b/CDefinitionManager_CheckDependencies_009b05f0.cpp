// CDefinitionManager::CheckDependencies(const std::vector<CWideString>&) -- when dependency checking is on, open the <compiled file>.cks checksum file beside the compiled definitions, look up the stored checksum of every source file the path list matches (keyed by lower-cased name), sort by name and CRC the checksums into DependencyCheckCRC (left 0 when checking is off)
// Leaf: ?CheckDependencies@CDefinitionManager@@IAEXABV?$vector@VCWideString@@V?$allocator@VCWideString@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009B05F0, length 705 bytes (`ret 4`).
// Name: Ego_r.pdb / FableWin.pdb (protected), the spelling the landed 0x009B08C0 binds.
// Callees: CWideString() 0x0099AED0 / ~CWideString 0x0099B510 / ToCharString 0x0099B2C0 / operator+ 0x0099BE70 / operator+(const wchar_t*)
//   0x0099BF30 (__fastcall), CAFile::SplitPath 0x00997620, CCharString copy ctor 0x0099EC30 / ~CCharString 0x0099EAE0 / GetAsLowerCase 0x0099ED10,
//   CChecksumCacheFile ctor 0x00A60C90 / dtor 0x00A60CE0 / Open 0x00A60D40 / GetChecksum 0x00A60FB0, CAFile::StartFileScan 0x00999C50 and
//   ScanNextFile 0x00999CB0 (__fastcall), vector<pair<CCharString, unsigned long> >::_M_insert_overflow 0x009B71B0, std::sort 0x009B8EF0
//   (__fastcall), the CRC table 0x0129A168, g_bCheckDefDependencies 0x0138E189, CRT free 0x00BFEA14.
// Layout: retail CDefinitionManager (PDB minus 0x10 from the 12-byte vectors ahead): CompiledFileName +0xb8, DependencyCheckCRC +0xbc.
//   The checksum file carries an __int64 (aligned `and esp,-8` frame).
// Shape: CVectorMap::Insert (push_back, then the sort flag) and push_back are expanded, _M_insert_overflow is called. The CRC is CCRC::Calc
//   (crc = (crc >> 8) ^ table[byte ^ (crc & 0xff)]) expanded over a local copy of each checksum.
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
