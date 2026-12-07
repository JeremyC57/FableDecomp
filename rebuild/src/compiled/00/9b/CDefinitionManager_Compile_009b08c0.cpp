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
// Port (agent BEH54, 2026-12-07): onto the shared headers. The row-local CMemoryDataOutputStream (with the made-up non-virtual
//   ??1CMemoryDataOutputStream@@QAE@XZ), CDiskFileWin32, CAFile, CWideString / CCharString and the CDefinitionManagerLayout subclass are
//   gone: engine/CDefinitionManager.h (COMPILE + PATHLISTS + the new COMPILE_BODY opt-in: the four protected callees and CompiledFileName
//   as CWideString), engine/CDiskFileWin32.h (DEFAULTCTOR: base ctor 0x0099A2F0, vtable 0x0122D06C, Pathname() 0x0099AED0, Opened = false),
//   engine/CMemoryDataOutputStream.h (the polymorphic retail class: dtor ??1CMemoryDataOutputStream@@UAE@XZ 0x00996B30, Ego_r + FableWin).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_COMPILE
#define FABLE_RETAIL_CDEFINITIONMANAGER_PATHLISTS
#define FABLE_RETAIL_CDEFINITIONMANAGER_COMPILE_BODY
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CAFILE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_TGA_DISK_POSITION_PASS29     // the header's out-of-line GetPosition (vftable slot 7 = 0x0099ABD0, as retail)
#define FABLE_RETAIL_CDISKFILEWIN32_DEFAULTCTOR
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CFILEDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAOUTPUTSTREAM
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CDefinitionManager.h"
#include "engine/CAFile.h"
#include "engine/CDiskFileWin32.h"
#include "engine/CDataInputStream.h"
#include "engine/CFileDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CMemoryDataOutputStream.h"
#include "engine/GFGetTime.h"                          // 0x009E1BC0 ?GFGetTime@@YINXZ (Ego_r.pdb / FableWin.pdb; NF133 q4294)

extern bool g_bLoadBinaryDefinitions;                    // 0x013CA7D8 (descriptive, landed)
extern bool g_bSaveBinaryDefinitions;                    // 0x0138E188 (descriptive, landed)

void CDefinitionManager::Compile()
{
    GFGetTime();
    CheckDependencies(SymbolPathList);
    GFGetTime();
    if (g_bLoadBinaryDefinitions && CAFile::PathExists(CompiledFileName)) {
        CDiskFileWin32 file;
        file.Open(CompiledFileName, FILE_ACCESS_READ, 4);
        CFileDataInputStream stream(file, 0x4000);
        GFGetTime();
        if (LoadBinaryDefinitions(stream)) {
            GFGetTime();
            return;
        }
    }
    GFGetTime();
    CreateSymbolsFromPathList(SymbolPathList, true);
    DoCompilePathList(CompilePathList, "");
    GFGetTime();
    RemoveUnusedMemory();
    if (g_bSaveBinaryDefinitions) {
        CDiskFileWin32 file;
        file.Open(CompiledFileName, FILE_ACCESS_CREATE, 4);
        CMemoryDataOutputStream stream;
        GFGetTime();
        SaveBinaryDefinitions(stream);
        file.Write(stream.PeekData(), stream.GetLength(), 0);
        GFGetTime();
        file.Close();
    }
}
