// CDefinitionManager::CheckDependencies(const CWideStringVector&) -- when dependency checking is on, open the <compiled file>.cks checksum file beside the compiled definitions, look up the stored checksum of every source file the path list matches (keyed by lower-cased name), sort by name and CRC the checksums into DependencyCheckCRC (left 0 when checking is off)
// Naming (agentNF31, 2026-11-12): CCharString::ToLower (0x0099ED10) respelled GetAsLowerCase: Ego_r.pdb 0x00AFA690 + FableWin.pdb
//   0x02F61580 ?GetAsLowerCase@CCharString@@QBE?AV1@XZ (fable_string.h declares it at 0x0099ED10).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009B05F0, length 705 bytes (`ret 4`).
// Callees: CWideString() 0x0099AED0 / ~CWideString 0x0099B510 / ConvertToCharString 0x0099B2C0 / operator+ 0x0099BE70 / operator+(const wchar_t*)
//   0x0099BF30 (__fastcall), SplitPath 0x00997620 (__fastcall), CCharString copy ctor 0x0099EC30 / ~CCharString 0x0099EAE0 / GetAsLowerCase 0x0099ED10,
//   checksum file ctor 0x00A60C90 / dtor 0x00A60CE0 / Open 0x00A60D40 / GetChecksum 0x00A60FB0, CAFile::StartFileScan 0x00999C50 / ScanNextFile
//   0x00999CB0 (__fastcall), vector _M_insert_overflow 0x009B71B0, sort 0x009B8EF0 (__fastcall), CRC32TAB
//   0x0129A168, CDefinitionManager::CreateChecksums 0x0138E189, CRT free 0x00BFEA14.
// Layout: retail CDefinitionManager (PDB minus 0x10 from the 12-byte vectors ahead): CompiledFileName +0xb8, DependencyCheckCRC +0xbc.
//   The checksum file carries an __int64 (aligned `and esp,-8` frame).
// Shape: engine/CVectorMap.h Insert, expanded; the grow path is the shared STLport body, called out of line. The CRC is the table loop crc = (crc >> 8) ^ table[byte ^ (crc & 0xff)]
//   inlined over a local copy of each checksum.
// Leaf: ?CheckDependencies@CDefinitionManager@@IAEXABV?$vector@VCWideString@@V?$allocator@VCWideString@@@std@@@std@@@Z
// Naming (NF540, 2026-11-30; NF533-1): Ego_r.pdb / FableWin.pdb ?CheckDependencies@CDefinitionManager@@IAEXABV?$vector@VCWideString@@V?$allocator@VCWideString@@@std@@@std@@@Z (protected; the
//   path list is the STLport std::vector<CWideString>), the spelling the landed 0x009B08C0 binds here. engine/CDefinitionManager.h does not
//   declare CheckDependencies, so the row-local model is respelled: the local CWideStringVector stand-in becomes std::vector<CWideString>
//   (stlport/fable_containers.h; only begin() / end() are used), the member protected. Was
//   ?CheckDependencies@CDefinitionManager@@QAEXABUCWideStringVector@@@Z.
// Naming wave 28 (family c697): the checksum file is CChecksumCacheFile (chunk 697: ~CChecksumCacheFile 0x00A60CE0, Ego_r
//   0x00C00700 after Close; ctor 0x00A60C90 ??0CChecksumCacheFile@@QAE@J@Z and Open 0x00A60D40 as the landed binders). Was a
//   separate CChecksumFile class (??0 / ??1 / ?Open@CChecksumFile@@).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING_GETASLOWERCASE
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CVECTORMAP_INSERT
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CAFILE_INSTALLERPATHS
#define FABLE_RETAIL_CAFILE_SPLITPATH_WIDE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
#include "engine/CAFile.h"
class CChecksumCacheFile {
public:
    __int64       Stamp;
    unsigned char _body[0x10];
    CChecksumCacheFile(long bufferSize);                // 0x00A60C90
    ~CChecksumCacheFile();                              // 0x00A60CE0
    void Open(const CWideString& path);                 // 0x00A60D40
    unsigned long GetChecksum(CWideString const&a0);   // 0x00A60FB0 (Ego_r.pdb ?GetChecksum@CChecksumCacheFile@@QAEKABVCWideString@@@Z)
};
// NF479 (Codex pass 29 name fixes): the CRC-32 table at 0x0129A168 is the global ?CRC32TAB@@3QBKB (raw Ego_r / FableWin / Ego_d PDB publics).
extern const unsigned long CRC32TAB[256];          // 0x0129A168 (was g_CRCTable)
typedef CVectorMap<CCharString, unsigned long> CFileChecksumMap;
typedef std::pair<CCharString, unsigned long> CFileChecksum;
inline unsigned long UpdateCRC(unsigned long crc, const void* data, unsigned long length)
{
    const unsigned char* bytes = (const unsigned char*)data;
    for (unsigned long i = 0; i < length; ++i)
        crc = (crc >> 8) ^ CRC32TAB[bytes[i] ^ (crc & 0xff)];
    return crc;
}

class CDefinitionManager {
public:
    unsigned char _pad000[0xb8];
    CWideString   CompiledFileName;                     // +0xb8
    unsigned long DependencyCheckCRC;                   // +0xbc
protected:
    static bool CreateChecksums;                        // 0x0138E189
    void CheckDependencies(const std::vector<CWideString>& paths);
};

void CDefinitionManager::CheckDependencies(const std::vector<CWideString>& paths)
{
    DependencyCheckCRC = 0;
    if (!CreateChecksums)
        return;
    CWideString drive;
    CWideString directory;
    CWideString name;
    CAFile::SplitPath(CompiledFileName, &drive, &directory, &name, 0);
    CWideString checksumPath = drive + directory + name + L".cks";
    CChecksumCacheFile checksums(0x10000);
    checksums.Open(checksumPath);
    CFileChecksumMap files;
    for (const CWideString* path = paths.begin(); path != paths.end(); ++path) {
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
        DependencyCheckCRC = UpdateCRC(DependencyCheckCRC, &checksum, 4);
    }
}