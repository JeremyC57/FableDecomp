// CDefinitionManager::CreateSymbolsFromPathList(const CWideStringVector&, long) -- first definition pass: for every directory spec in the path list, scan the matching files (names lower-cased), sort them, then for each file read it whole into a NUL-terminated buffer, strip // and /* */ comments, record its pathname as the current file name and parse the text for symbols; finally finalise both symbol tables
// Naming (agentNF31, 2026-11-12): CCharString::ToLower (0x0099ED10) respelled GetAsLowerCase: Ego_r.pdb 0x00AFA690 + FableWin.pdb
//   0x02F61580 ?GetAsLowerCase@CCharString@@QBE?AV1@XZ (fable_string.h declares it at 0x0099ED10).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009AEF60, length 625 bytes (`ret 8`).
// Callees: CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0 / operator= 0x0099EFB0 / ToLower 0x0099ED10 / ToWideString 0x0099E480,
//   CWideString() 0x0099AED0 / copy ctor 0x0099B720 / ~CWideString 0x0099B510 / ConvertToCharString 0x0099B2C0, ScanFirstFile 0x00999C50 /
//   ScanNextFile 0x00999CB0 (__fastcall), vector<CWideString>::_M_insert_overflow 0x00412330, std::sort
//   0x009B8440 (__fastcall), CDiskFileWin32(const CWideString&, FileAccessType, unsigned long) 0x0099AD80 / Read 0x0099A960 / Close 0x0099A920,
//   ~CBaseClassNonCopyable 0x0099A300, operator new[] / delete[], GFRemoveComments 0x00A60410 (__fastcall), ParseStringForSymbols 0x009ADE90, symbol-table
//   finalise 0x009E5C30, CRT free 0x00BFEA14.
// Layout: retail CDefinitionManager (PDB minus 0x10 from the 12-byte vectors ahead): symbol tables +0x58 / +0x60, CurrentFilename +0xb4.
//   CDiskFileWin32 0x1c bytes (vtable 0x0122D06C, Length +0x0c, Pathname +0x18). Modelled locally.
// Shape: std::vector<CWideString> of the shared STLport header; its grow-insert is called out of line, so the vector stays in edi/esi as in
//   Fable.exe. The chained ToCharString().GetAsLowerCase().ToWideString() pre-pushes
//   every hidden-return slot; Read is called qualified to get the direct call.
// Leaf: ?CreateSymbolsFromPathList@CDefinitionManager@@IAEXABV?$vector@VCWideString@@V?$allocator@VCWideString@@@std@@@std@@_N@Z
// Naming wave 27 (family dm, DECISIONS_W26 D5): CreateSymbolsFromPathList is protected with a bool flag, passed on to
//   the protected ParseStringForSymbols(const char*, bool) 0x009ADE90 (both PDBs). Was public with a long flag (QAE ..J).
//   The two symbol maps (Ego_r PSymbolMap / PDefinitionSymbolMap) end with CSymbolMap::UpdateDirty 0x009E5C30 (both PDBs,
//   const; chunk 695), which this row had spelled ?Finalise@CSymbolTable (no Finalise in either PDB).
// Naming wave 26 (family vws): the vector is STLport 4.6 std::vector<CWideString, allocator<CWideString> >; its grow-insert 0x00412330
//   is the protected ?_M_insert_overflow@?$vector@VCWideString@@V?$allocator@VCWideString@@@std@@@std@@IAEXPAVCWideString@@ABV3@ABU__false_type@2@I_N@Z
//   (size_type unsigned int; c691 queue). Was CWideStringVector::_M_insert_overflow(..., const __false_type&, unsigned int, bool).
// Kit C_UITABLES_4 (2026-12-25): the strings and std::vector come from fable_string.h and stlport/fable_containers.h; every copy of a vector member in this
//   object now equals its home (0x00412130, 0x00412330). They were local classes with their own bodies.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_CCHARSTRING_GETASLOWERCASE
#include "rebuild_abi.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
void* __cdecl operator new[](unsigned int size);           // 0x00BFEB22
void __cdecl operator delete[](void* p);                   // 0x00BFEB1C
class CBaseClassNonCopyable {
protected:
    virtual ~CBaseClassNonCopyable();                                           // 0x0099A300
};
enum FileAccessType { FILE_ACCESS_READ = 1, FILE_ACCESS_WRITE = 4 };
class CASuspendableProcess;
class CDiskFileWin32 : public CBaseClassNonCopyable { public:                         // vtable 0x0122D06C, 0x1c bytes
    virtual void Open(const CWideString& pathname, FileAccessType access, unsigned long flags);   // slot 1
    virtual void Close();                               // 0x0099A920 (slot 2)
    virtual void Read(void* data, long size, CASuspendableProcess* process);   // 0x0099A960 (slot 3)
    long        AccessType;                             // +0x04
    long        Position;                               // +0x08
    long        Length;                                 // +0x0c
    void*       WinFileHandle;                          // +0x10
    bool        Opened;                                 // +0x14
    CWideString Pathname;                               // +0x18
    CDiskFileWin32(const CWideString& pathname, FileAccessType access, unsigned long flags);   // 0x0099AD80
    ~CDiskFileWin32() { Close(); }
    CWideString GetPathname() const { return Pathname; }
};
struct CFileScanState { long _body[2]; };
bool __fastcall ScanFirstFile(const CWideString& directory, CFileScanState& state, CWideString& fileName);   // 0x00999C50
bool __fastcall ScanNextFile(const CWideString& directory, CFileScanState& state, CWideString& fileName);    // 0x00999CB0
void __fastcall GFRemoveComments(char* text, const char* start, const char* end);   // 0x00A60410
void __fastcall SortWideStrings(CWideString* first, CWideString* last);   // 0x009B8440 (std::sort<CWideString*>)
class CSymbolMap { public: void UpdateDirty() const; };   // 0x009E5C30 (Ego_r.pdb / FableWin.pdb ?UpdateDirty@CSymbolMap@@QBEXXZ)

class CDefinitionManager {
public:
    unsigned char _pad000[0x58];
    CSymbolMap*   PSymbolMap;                           // +0x58 CCountedPointer<CSymbolMap> PSymbolMap (its pointer word)
    unsigned char _pad05c[4];
    CSymbolMap*   PDefinitionSymbolMap;                 // +0x60 CCountedPointer<CSymbolMap> PDefinitionSymbolMap
    unsigned char _pad064[0xb4 - 0x64];
    CCharString   CurrentFileName;                      // +0xb4
protected:                                              // Ego_r.pdb / FableWin.pdb IAE
    void ParseStringForSymbols(const char* text, bool instantiate);   // 0x009ADE90
    void CreateSymbolsFromPathList(const std::vector<CWideString>& paths, bool instantiate);
};

void CDefinitionManager::CreateSymbolsFromPathList(const std::vector<CWideString>& paths, bool instantiate)
{
    CCharString functionName("DefinitionManager : CreateSymbolsFromPathList");
    for (const CWideString* path = paths.begin(); path != paths.end(); ++path) {
        CWideString fileName;
        CFileScanState scan;
        std::vector<CWideString> files;
        if (ScanFirstFile(*path, scan, fileName)) {
            do {
                files.push_back(fileName.ToCharString().GetAsLowerCase().ToWideString());
            } while (ScanNextFile(*path, scan, fileName));
        }
        long count = files.size();
        SortWideStrings(files.begin(), files.end());
        for (long i = 0; i < count; ++i) {
            CDiskFileWin32 file(files[i], FILE_ACCESS_READ, 2);
            char* buffer = new char[file.Length + 1];
            file.CDiskFileWin32::Read(buffer, file.Length, 0);
            buffer[file.Length] = 0;
            GFRemoveComments(buffer, "//", "\n");
            GFRemoveComments(buffer, "//", "\r");
            GFRemoveComments(buffer, "/*", "*/");
            CurrentFileName = file.GetPathname().ToCharString();
            ParseStringForSymbols(buffer, instantiate);
            delete[] buffer;
        }
    }
    PSymbolMap->UpdateDirty();
    PDefinitionSymbolMap->UpdateDirty();
}