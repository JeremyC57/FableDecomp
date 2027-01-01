// CScriptDefinitionManager::InitAndCompile() -- build the script-def symbol path list (bank headers, PC bank headers, Data\Defs\ScriptDefs headers, thing_def.h, ScriptDefs defs) and compile path list (ScriptDefs .tpl and .def), hand both to the definition manager, compile, drop the symbols, save the def string table when binary definitions are saved, and set the global script def
// Leaf: ?InitAndCompile@CScriptDefinitionManager@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CD3F50, 867 bytes, plain `ret` (slot 2 of the CScriptDefinitionManager vtable 0x012C2648, whose slot 0 is
//   the ??_G at 0x00CD4330); name in Ego_r.pdb and FableWin.pdb (?InitAndCompile@CScriptDefinitionManager@@UAEXXZ). No EH frame.
// Callees: CWideString(const unsigned short*) 0x0099B6B0 / copy 0x0099B720 / dtor 0x0099B510; operator+ 0x0099BF30 / 0x0099BE70 (__fastcall,
//   hidden result in ecx); NBankFileManager::GetHeaderDir 0x009A76A0 (Ego_r ?GetHeaderDir@NBankFileManager@@YI?AVCWideString@@XZ, returns
//   SymbolHeaderDir); vector<CWideString>::_M_insert_overflow 0x00412330 and operator= 0x00433DF0; CDefinitionManager::Compile 0x009B08C0 and
//   ClearSymbols 0x009ACB10; CDefStringTable::SaveTable(bool) 0x009D4CE0 on GDefStringTable 0x013CA828; SetGlobalScriptDef 0x00CBF647; free 0x00BFEA14.
// Shape: the "Data\Defs\" directory is a CWideString temporary built right where it is used: retail pushes the right operand of operator+ first
//   and builds the directory after it (a call to the inline NResourceDirectoryNames::GetDefDir builds it before the push, probes 5-10).
//   STLport 4.6 push_back is inline (null-checked placement copy, else _M_insert_overflow with the __false_type tag); the first push to each empty
//   vector folds to position 0. VC7.1 keeps the vectors' finish pointers in esi/edi across calls only when it sees the bodies of the two members
//   that receive a vector's address (_M_insert_overflow, operator=; GOTCHAS retry 10f/11b): both are the bodies of stlport/fable_containers.h.
// Inline-budget: FABLE_RETAIL_STLP_VECTOR_ASSIGN_GROW_FORCEINLINE, _COPY_SIZE_FORCEINLINE, _DESTROY_DISPATCH_FORCEINLINE (shared header) -- the
//   copy of vector<CWideString>::operator= 0x00433DF0 (369 bytes) expands _M_allocate_and_copy, _M_clear, __copy_ptrs and the range _Destroy as in
//   Fable.exe; without them it calls them (208 to 284 bytes). This row's own bytes do not change.
// Globals: 0x0138E188 is the descriptive g_bSaveBinaryDefinitions (as in the landed CDefinitionManager::Compile); GDefStringTable is PDB.
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26   // 0x0040DD60 takes first / last in ecx / edx
#define FABLE_RETAIL_STLP_VECTOR_C                                // operator= 0x00433DF0 with its body
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN_GROW_FORCEINLINE
#define FABLE_RETAIL_STLP_COPY_SIZE_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
namespace std {
#ifdef _MSC_VER
#pragma optimize("s", on)       // 0x00433D8A is SIZE code in Fable.exe
#endif
template<> inline CWideString* FABLE_FASTCALL __uninitialized_copy(const CWideString* first, const CWideString* last, CWideString* result, const __false_type&)
{
    CWideString* cur = result;
    for (; first != last; ++first, ++cur)
        _Construct(&*cur, *first);
    return cur;
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
}
namespace NBankFileManager { CWideString __fastcall GetHeaderDir(); }                  // 0x009A76A0
class CDefStringTable { public: void SaveTable(bool lock); };   // 0x009D4CE0
extern CDefStringTable GDefStringTable;                       // 0x013CA828
extern bool g_bSaveBinaryDefinitions;                         // 0x0138E188
void __fastcall SetGlobalScriptDef();                         // 0x00CBF647
class CDefinitionManager {
public:
    virtual ~CDefinitionManager();
    virtual void v1();
    virtual void InitAndCompile();
    unsigned char _pad04[0x40 - 0x04];
    std::vector<CWideString> SymbolPathList;           // +0x40
    std::vector<CWideString> CompilePathList;          // +0x4c
    unsigned char _pad58[0xd8 - 0x58];
    void Compile();                                    // 0x009B08C0
    void ClearSymbols();                               // 0x009ACB10
};
class CScriptDefinitionManager : public CDefinitionManager {
public:
    virtual void InitAndCompile();
};
void CScriptDefinitionManager::InitAndCompile()
{
    std::vector<CWideString> symbolPaths;
    std::vector<CWideString> compilePaths;
    CWideString platform(L"pc\\");
    symbolPaths.push_back(NBankFileManager::GetHeaderDir() + L"*.h");
    symbolPaths.push_back(NBankFileManager::GetHeaderDir() + platform + L"*.h");
    symbolPaths.push_back(CWideString(L"Data\\Defs\\") + L"ScriptDefs\\*.h");
    symbolPaths.push_back(CWideString(L"Data\\Defs\\") + L"thing_def.h");
    symbolPaths.push_back(CWideString(L"Data\\Defs\\") + L"ScriptDefs\\*.def");
    compilePaths.push_back(CWideString(L"Data\\Defs\\") + L"ScriptDefs\\*.tpl");
    compilePaths.push_back(CWideString(L"Data\\Defs\\") + L"ScriptDefs\\*.def");
    SymbolPathList = symbolPaths;
    CompilePathList = compilePaths;
    Compile();
    ClearSymbols();
    if (g_bSaveBinaryDefinitions)
        GDefStringTable.SaveTable(true);
    SetGlobalScriptDef();
}