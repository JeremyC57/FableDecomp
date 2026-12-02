// 009b08c0 CDefinitionManager::Compile
// Flags: /O2 /Oy /W3
// Leaf: ?Compile@CDefinitionManager@@QAEXXZ
// Naming (NF449 gen, 2026-11-25): callee-only respell of this row's base / member construct calls to the PDB constructor spelling
//   (T1 tracker; target self rows' Leaf): the row's own bodiless model ctor takes the PDB parameter types, call sites pass *x:
//   0x00994700 ??0CFileDataInputStream@@QAE@AAVCAFile@@K@Z (was ??0CFileDataInputStream@@QAE@PAVCDiskFileWin32@@K@Z)
// Bring the definitions up to date: check the symbol-path dependencies, then try the compiled binary file when
// binary loading is on and the file exists. When that fails, build the symbols from the symbol paths, compile the
// compile paths, drop unused memory, and (when binary saving is on) write the definitions to the compiled file
// through a memory stream.
// Callees: GFGetTime 0x009E1BC0 (__fastcall, double, the result dropped), CheckDependencies 0x009B05F0,
// PathExists 0x00999230 (__fastcall), CBaseClassNonCopyable ctor 0x0099A2F0 / dtor 0x0099A300, CWideString
// ctor 0x0099AED0 / dtor 0x0099B510, CDiskFileWin32::Open 0x0099A6A0 / Close 0x0099A920 / Write 0x0099AA90,
// CFileDataInputStream ctor 0x00994700 / dtor 0x00994780, LoadBinaryDefinitions 0x009AFB90,
// CreateSymbolsFromPathList 0x009AEF60, CCharString(const char*, long) 0x0099EBF0 / dtor 0x0099EAE0,
// DoCompilePathList 0x009AF480, RemoveUnusedMemory 0x009AE5F0, CMemoryDataOutputStream ctor 0x00996AF0 /
// GetSize 0x00994B40 / GetData 0x00995E70 / dtor 0x00996B30, SaveBinaryDefinitions 0x009AF7A0.
// Naming (naming wave 24): Ego_r.pdb / FableWin.pdb ?Compile@CDefinitionManager@@QAEXXZ (labels_chunk691; the caller 0x00CD3F50 binds
//   it). The row defined it on a NDefinitionManager::CDefinitionManager stand-in; now the PDB class itself over the engine header's
//   layout (the rename pattern of the landed CompileString / RecompileAllDefs rows), with its callees at their PDB access (IAE for
//   CheckDependencies / CreateSymbolsFromPathList / DoCompilePathList / RemoveUnusedMemory) on std::vector<CWideString>.
// Globals: bytes 0x013CA7D8 (load binary definitions) and 0x0138E188 (save binary definitions), descriptive names.
// NF181 (2026-11-20, q11902): the local CBaseClassNonCopyable default ctor is protected (Ego_r.pdb / FableWin.pdb
//   ??0CBaseClassNonCopyable@@IAE@XZ, engine/CBaseClassNonCopyable.h); access only, was public (QAE).
#define CDefinitionManager CDefinitionManagerLayout
#include "engine/CDefinitionManager.h"
#undef CDefinitionManager
// wfr3 C16 (u29): CFileDataInputStream is engine/CFileDataInputStream.h (FABLE_RETAIL_CFILEDATAINPUTSTREAM on the retail
//   FABLE_RETAIL_CDATAINPUTSTREAM base): Ego_r / FableWin ??1CFileDataInputStream@@UAE@XZ (0x00994780, that row's self; the local
//   stream's destructor is called directly) and ??0CFileDataInputStream@@QAE@AAVCAFile@@K@Z (0x00994700). Was a row-local
//   CFileDataInputStream with a non-virtual destructor (??1CFileDataInputStream@@QAE@XZ).
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CFILEDATAINPUTSTREAM
#include "engine/CDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/GFGetTime.h"                          // 0x009E1BC0 ?GFGetTime@@YINXZ (Ego_r.pdb / FableWin.pdb; NF133 q4294)
#include "engine/CBaseClassNonCopyable.h"                 // (pulled in by the retail CDataInputStream; was a row-local model)
class CWideString { public:
    void* PStringData;
    CWideString();                                       // 0x0099AED0
    ~CWideString();                                      // 0x0099B510
};
class CCharString { public:
    void* PStringData;
    CCharString(const char* text, long length = -1);     // 0x0099EBF0
    ~CCharString();                                      // 0x0099EAE0
};
class CAFile { public: static bool __fastcall PathExists(const CWideString& path); };     // 0x00999230
enum FileAccessType { FILE_ACCESS_READ = 1, FILE_ACCESS_WRITE = 4 };
class CASuspendableProcess;
// Layout: engine/CDiskFileWin32.h (vptr 0x0122D06C, Opened +0x14, Pathname +0x18), as in CDefStringTable::LoadTable.
class CDiskFileWin32 : public CBaseClassNonCopyable { public:
    long        AccessType;                              // +0x04
    long        Position;                                // +0x08
    long        Length;                                  // +0x0c
    void*       WinFileHandle;                           // +0x10
    bool        Opened;                                  // +0x14
    CWideString Pathname;                                // +0x18
    CDiskFileWin32() { Opened = false; }
    virtual ~CDiskFileWin32() { Close(); }
    virtual void Open(const CWideString& pathname, FileAccessType access, unsigned long flags);   // 0x0099A6A0
    virtual void Close();                                // 0x0099A920
    virtual void Write(const void* data, long size, CASuspendableProcess* process);              // 0x0099AA90
};
#include "engine/CFileDataInputStream.h"
class CMemoryDataOutputStream : public CDataOutputStream {
public:
    unsigned long GetLength() const;   // 0x00994B40 (Ego_r.pdb ?GetLength@CMemoryDataOutputStream@@QBEKXZ)
private:
public:
    void const* PeekData() const;   // 0x00995E70 (Ego_r.pdb ?PeekData@CMemoryDataOutputStream@@QBEPBXXZ)
private: public:      // 0x18 bytes
    unsigned char _body[0x10];
    CMemoryDataOutputStream();                           // 0x00996AF0
    ~CMemoryDataOutputStream();                          // 0x00996B30
};
namespace std {
template <class _Tp> class allocator { };
template <class _Tp, class _Alloc = allocator<_Tp> > class vector { public: _Tp* _M_start; _Tp* _M_finish; _Tp* _M_end_of_storage; };
}
extern bool g_bLoadBinaryDefinitions;                    // 0x013CA7D8
extern bool g_bSaveBinaryDefinitions;                    // 0x0138E188
// Layout: engine/CDefinitionManager.h with the retail 12-byte STLport containers (SymbolPathList +0x40,
// CompilePathList +0x4c, CompiledFileName +0xb8; landed destructor 0x009B02E0).
class CDefinitionManager : public CDefinitionManagerLayout {
public:
    const std::vector<CWideString>& GetSymbolPathList() const { return *(const std::vector<CWideString>*)SymbolPathList; }
    const std::vector<CWideString>& GetCompilePathList() const { return *(const std::vector<CWideString>*)CompilePathList; }
    const CWideString& GetCompiledFileName() const { return *(const CWideString*)&CompiledFileName_PStringData; }
    bool LoadBinaryDefinitions(CDataInputStream& stream);                             // 0x009AFB90
    void SaveBinaryDefinitions(CDataOutputStream& stream);                            // 0x009AF7A0
    void Compile();
protected:
    void CheckDependencies(const std::vector<CWideString>& paths);                    // 0x009B05F0
    void CreateSymbolsFromPathList(const std::vector<CWideString>& paths, bool clear);     // 0x009AEF60
    void DoCompilePathList(const std::vector<CWideString>& paths, const CCharString& prefix);   // 0x009AF480
    void RemoveUnusedMemory();                                                        // 0x009AE5F0
};
void CDefinitionManager::Compile()
{
    GFGetTime();
    CheckDependencies(GetSymbolPathList());
    GFGetTime();
    if (g_bLoadBinaryDefinitions && CAFile::PathExists(GetCompiledFileName())) {
        CDiskFileWin32 file;
        file.Open(GetCompiledFileName(), FILE_ACCESS_READ, 4);
        CFileDataInputStream stream(*reinterpret_cast<CAFile*>(&file), 0x4000);
        GFGetTime();
        if (LoadBinaryDefinitions(stream)) {
            GFGetTime();
            return;
        }
    }
    GFGetTime();
    CreateSymbolsFromPathList(GetSymbolPathList(), true);
    DoCompilePathList(GetCompilePathList(), "");
    GFGetTime();
    RemoveUnusedMemory();
    if (g_bSaveBinaryDefinitions) {
        CDiskFileWin32 file;
        file.Open(GetCompiledFileName(), FILE_ACCESS_WRITE, 4);
        CMemoryDataOutputStream stream;
        GFGetTime();
        SaveBinaryDefinitions(stream);
        file.Write(((CMemoryDataOutputStream*)&stream)->PeekData(), ((CMemoryDataOutputStream*)&stream)->GetLength(), 0);
        GFGetTime();
        file.Close();
    }
}