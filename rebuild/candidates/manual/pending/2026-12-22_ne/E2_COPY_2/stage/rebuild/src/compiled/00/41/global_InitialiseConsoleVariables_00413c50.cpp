// InitialiseConsoleVariables() -- register the start-up console commands and variables, then run the user settings files
// Leaf: ?InitialiseConsoleVariables@@YIXXZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe @ 0x00413C50, 4158 bytes, `ret`; called once from 0x004025A1. Landed name kept (fable_gfmain.h:
// `void FABLE_FASTCALL InitialiseConsoleVariables()`). Body: CConsole::Initialise('a', key 0x1E, no font bank), then 25
// CConsole::AddInput(new ...) registrations, each through the inlined CTBaseSingleton<CConsole>::Get() (create the
// console on first use): three CConsoleClasslessCommand (0x18 bytes; GConsoleSetLevel / GConsoleSetStartingHolySite take a
// string parameter, GConsoleEnableCodeSectionLoading a bool) and 22 CConsoleVariable (0x10 bytes: bool / long / float
// references). The console names are the retail strings (0x0122E6B4..0x0122E8B4). The CCharString name temporaries are
// conditional (built only when operator new succeeded): VC7.1 tracks them in a flag word (ebx bits 1..0x1000000).
// Finally default_userst.ini is run (CConsole::RunScript) when it exists (CAFile::PathExists) and userst.ini when the 0x01375444 flag is set;
// those last two Get() calls are out of line (VC7.1's inline budget for this function is spent).
// Names (Ego_r.pdb / FableWin.pdb): GConsoleSetLevel, GConsoleSetStartingHolySite, GConsoleEnableCodeSectionLoading (both
// PDBs list them as plain names next to the other GConsole* handlers); CConsoleInputBase / CConsoleCommandBase /
// CConsoleClasslessCommand / CConsoleVariable (vtables 0x0122E5B0 / 0x0122E638 / 0x0122E65C / 0x0122E5C8, ctors
// ??0CConsoleClasslessCommand@@QAE@ABVCCharString@@P6IXABV?$vector@VCGenericVar@@...@Z...ABW4EGenericVarType@@@Z and
// ??0CConsoleVariable@@QAE@ABVCCharString@@AA_N@Z / AAJ / AAM in Ego_r), CConsoleCommandParameters(EGenericVarType)
// 0x009EBB30, CConsole::AddInput 0x009EC5E0, CConsole::Initialise(char, EInputKey, const CFontBank*) 0x009ED190,
// CConsole::RunScript(const CWideString&) 0x009EC890, CConsole::CConsole 0x009ECD80,
// CCountedPointer<CConsole>::Reset 0x00413520, CTBaseSingleton<CConsole>::Get 0x00414C90 / Instance 0x013CAA40,
// CAFile::PathExists 0x00999230, CCharString(const char*, long) 0x0099EBF0 / copy 0x0099EC30 / dtor 0x0099EAE0,
// CWideString(const unsigned short*) 0x0099B6B0 / dtor 0x0099B510, operator new 0x00BFEA1A.
// EGenericVarType values (CGenericVarRef readers 0x00A63CC0 / 0x00A63D20): 1 long, 3 float, 4 bool, 5 string.
// Globals: the variable names are descriptive from their console names except the bound g_WADBuildEnabled 0x01375459,
// g_bLoadFromAnyDirectory 0x013B8646 and g_bRuntimeLevelFiles 0x013B8616; the ten pool sizes are the members of the
// default CEngineMemoryInit 0x0137549C (Ego_r.pdb CEngineMemoryInit member names, 0x28 bytes).
// Layout: CConsoleInputBase = vptr + Name (Ego_r 8 bytes); CConsoleCommandBase + Parameters +0x08 (retail 0x14: the
// shared header); CConsoleClasslessCommand + CommandFunc +0x14; CConsoleVariable + CGenericVarRef Var +0x08.
class CCharString
{
public:
    CCharString(const char* text, long length = -1);                                // 0x0099EBF0
    CCharString(const CCharString& other);                                          // 0x0099EC30
    ~CCharString();                                                                 // 0x0099EAE0
    void* PStringData;
};
class CWideString
{
public:
    CWideString(const unsigned short* text);                                        // 0x0099B6B0
    ~CWideString();                                                                 // 0x0099B510
    void* PStringData;
};
namespace std
{
    template <class T> class allocator;
    template <class T, class A = allocator<T> > class vector;
}
class CGenericVar;
class CFontBank;
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_DECL_ONLY   // only declared: Reset<CConsole> is 0x00413520
#include "engine/CCountedPointer.h"
extern "C" void __cdecl free(void* p);                                              // 0x00BFEA14
enum EGenericVarType { };
enum EInputKey { };

class CGenericVarRef
{
public:
    EGenericVarType Type;                                                           // +0x00
    void*           PVar;                                                           // +0x04 (union of the typed pointers)
    CGenericVarRef(bool& var) : Type((EGenericVarType)4), PVar(&var) { }
    CGenericVarRef(long& var) : Type((EGenericVarType)1), PVar(&var) { }
    CGenericVarRef(float& var) : Type((EGenericVarType)3), PVar(&var) { }
};

class CConsole;

class CConsoleInputBase
{
public:
    CConsoleInputBase(const CCharString& name) : Name(name) { }
    virtual ~CConsoleInputBase() { }
protected:
    virtual bool ProcessCommandLine(const CCharString& line, CConsole& console) = 0;
    virtual CCharString GetFormattedName() const = 0;
    virtual CCharString GetTypeAsString() const = 0;
    virtual CCharString GetHelp() = 0;
public:
    CCharString Name;                                                               // +0x04
};

class CConsoleCommandParameters
{
public:
    CConsoleCommandParameters(EGenericVarType type);                                // 0x009EBB30
    ~CConsoleCommandParameters() { if (_M_start) free(_M_start); }
    EGenericVarType* _M_start;                                                      // ParamTypes, a vector<EGenericVarType>
    EGenericVarType* _M_finish;
    EGenericVarType* _M_end_of_storage;
};

class CConsoleCommandBase : public CConsoleInputBase
{
public:
    CConsoleCommandBase(const CCharString& name, EGenericVarType type) : CConsoleInputBase(name), Parameters(type) { }
    virtual ~CConsoleCommandBase() { }                                              // 0x00414F90
protected:
    virtual bool ProcessCommandLine(const CCharString& line, CConsole& console);   // slot 1 0x009EBDD0
    virtual CCharString GetFormattedName() const;                                  // slot 2 0x009EA3A0
    virtual CCharString GetTypeAsString() const;                                   // slot 3 0x00414F70
    virtual CCharString GetHelp();                                                 // slot 4 0x009EA7D0
public:
    virtual void CallCommandFunction(const std::vector<CGenericVar>& args) const = 0;
    CConsoleCommandParameters Parameters;                                           // +0x08
};

class CConsoleClasslessCommand : public CConsoleCommandBase
{
public:
    typedef void (__fastcall* TCommandFunc)(const std::vector<CGenericVar>& args);
    CConsoleClasslessCommand(const CCharString& name, TCommandFunc func, const EGenericVarType& type)
        : CConsoleCommandBase(name, type), CommandFunc(func) { }
    virtual void CallCommandFunction(const std::vector<CGenericVar>& args) const;   // slot 5 0x00415040
    TCommandFunc CommandFunc;                                                       // +0x14
};

class CConsoleVariable : public CConsoleInputBase
{
public:
    CConsoleVariable(const CCharString& name, bool& var) : CConsoleInputBase(name), Var(var) { }
    CConsoleVariable(const CCharString& name, long& var) : CConsoleInputBase(name), Var(var) { }
    CConsoleVariable(const CCharString& name, float& var) : CConsoleInputBase(name), Var(var) { }
private:
    virtual bool ProcessCommandLine(const CCharString& line, CConsole& console);   // slot 1 0x009EC430
    virtual CCharString GetFormattedName() const;                                  // slot 2 0x009EA490
    virtual CCharString GetTypeAsString() const;                                   // slot 3 0x00413700
    virtual CCharString GetHelp();                                                 // slot 4 0x009EA3C0
public:
    CGenericVarRef Var;                                                             // +0x08
};

class CConsole
{
public:
    CConsole();                                                                     // 0x009ECD80
    void Initialise(char toggleKey, EInputKey key, const CFontBank* font);          // 0x009ED190
    void AddInput(CConsoleInputBase* input);                                        // 0x009EC5E0
    void RunScript(const CWideString& filename);                            // 0x009EC890
    unsigned char _body[0x9c];
};


template <class T> class CTBaseSingleton
{
public:
    static T& __fastcall Get()                                                      // 0x00414C90 (CConsole)
    {
        if (PClass.IsNull())
            PClass.Reset(new T);
        return *PClass.Data;
    }
private:
    static CCountedPointer<T> PClass;                                             // 0x013CAA40 (CConsole) (private static, Ego_d ?PClass@...0V...A)
public:
};

class CAFile
{
public:
    static bool __fastcall PathExists(const CWideString& path);                     // 0x00999230
};

class CEngineMemoryInit
{
public:
    long  LandscapePoolSize;                                                        // +0x00
    float LandscapePhysicalMemoryRatio;                                             // +0x04
    long  LandscapeVirtualMemoryMinSize;                                            // +0x08
    long  MeshPoolSize;                                                             // +0x0c
    long  MeshStatsPoolSize;                                                        // +0x10
    float MeshPhysicalMemoryRatio;                                                  // +0x14
    long  HiresTextureMemory;                                                       // +0x18
    long  PhysicsMeshPoolSize;                                                      // +0x1c
    long  AnimationPoolSize;                                                        // +0x20
    long  ClothPoolSize;                                                            // +0x24
};
extern CEngineMemoryInit GEngineMemoryInit;                                 // 0x0137549C (Ego_r / FableWin / Ego_d publics; NF236: was g_DefaultEngineMemoryInit)
void __fastcall GConsoleSetLevel(const std::vector<CGenericVar>& args);             // 0x00413800
void __fastcall GConsoleSetStartingHolySite(const std::vector<CGenericVar>& args);  // 0x00413840
void __fastcall GConsoleEnableCodeSectionLoading(const std::vector<CGenericVar>& args);// 0x00413880
extern bool g_bUsePhysicalDVD;                                                      // 0x013B85F2
extern bool g_bLoadFromAnyDirectory;                                                // 0x013B8646 (bound name)
extern bool g_bRunFromDVD;                                                          // 0x013B8615
extern bool g_bRuntimeLevelFiles;                                                   // 0x013B8616 (bound name)
extern bool GUseCompiledAnimationEvents;                                          // 0x013B860A
extern bool g_bUseCompiledGlobalThings;                                             // 0x013B8609
extern bool g_bUseCompiledDefs;                                                     // 0x013B8617
extern bool g_bUseCompiledWorldFiles;                                               // 0x013B8618
extern bool g_bUseCompiledSoundSymbols;                                             // 0x013B8619
extern bool GAllowDataGeneration;                                                      // 0x01375459 (bound name) (Ego_r / FableWin / Ego_d publics; NF236: was g_WADBuildEnabled)
extern long g_InstallerBufferSize;                                                  // 0x01375494
extern long g_NoInstallBuffers;                                                     // 0x01375498
extern bool g_bExecuteUserSettingsFile;                                             // 0x01375444 (descriptive)

void __fastcall InitialiseConsoleVariables()
{
    CTBaseSingleton<CConsole>::Get().Initialise('a', (EInputKey)0x1e, 0);
    CTBaseSingleton<CConsole>::Get().AddInput(new CConsoleClasslessCommand("SetLevel", GConsoleSetLevel, (EGenericVarType)5));
    CTBaseSingleton<CConsole>::Get().AddInput(new CConsoleClasslessCommand("SetStartingHolySite", GConsoleSetStartingHolySite, (EGenericVarType)5));
    CTBaseSingleton<CConsole>::Get().AddInput(new CConsoleClasslessCommand("EnableCodeSectionLoading", GConsoleEnableCodeSectionLoading, (EGenericVarType)4));
    CTBaseSingleton<CConsole>::Get().AddInput(new CConsoleVariable("UsePhysicalDVD", g_bUsePhysicalDVD));
    CTBaseSingleton<CConsole>::Get().AddInput(new CConsoleVariable("UseRetailSaveGameSystem", g_bLoadFromAnyDirectory));
    CTBaseSingleton<CConsole>::Get().AddInput(new CConsoleVariable("RunFromDVD", g_bRunFromDVD));
    CTBaseSingleton<CConsole>::Get().AddInput(new CConsoleVariable("UseRetailBanks", g_bRuntimeLevelFiles));
    CTBaseSingleton<CConsole>::Get().AddInput(new CConsoleVariable("UseCompiledAnimationEvents", GUseCompiledAnimationEvents));
    CTBaseSingleton<CConsole>::Get().AddInput(new CConsoleVariable("UseCompiledGlobalThings", g_bUseCompiledGlobalThings));
    CTBaseSingleton<CConsole>::Get().AddInput(new CConsoleVariable("UseCompiledDefs", g_bUseCompiledDefs));
    CTBaseSingleton<CConsole>::Get().AddInput(new CConsoleVariable("UseCompiledWorldFiles", g_bUseCompiledWorldFiles));
    CTBaseSingleton<CConsole>::Get().AddInput(new CConsoleVariable("UseCompiledSoundSymbols", g_bUseCompiledSoundSymbols));
    CTBaseSingleton<CConsole>::Get().AddInput(new CConsoleVariable("AllowDataGeneration", GAllowDataGeneration));
    CTBaseSingleton<CConsole>::Get().AddInput(new CConsoleVariable("InstallerBufferSize", g_InstallerBufferSize));
    CTBaseSingleton<CConsole>::Get().AddInput(new CConsoleVariable("NoInstallBuffers", g_NoInstallBuffers));
    CTBaseSingleton<CConsole>::Get().AddInput(new CConsoleVariable("LandscapePoolSize", GEngineMemoryInit.LandscapePoolSize));
    CTBaseSingleton<CConsole>::Get().AddInput(new CConsoleVariable("LandscapePhysicalMemoryRatio", GEngineMemoryInit.LandscapePhysicalMemoryRatio));
    CTBaseSingleton<CConsole>::Get().AddInput(new CConsoleVariable("LandscapeVirtualMemoryMinSize", GEngineMemoryInit.LandscapeVirtualMemoryMinSize));
    CTBaseSingleton<CConsole>::Get().AddInput(new CConsoleVariable("MeshPoolSize", GEngineMemoryInit.MeshPoolSize));
    CTBaseSingleton<CConsole>::Get().AddInput(new CConsoleVariable("MeshStatsPoolSize", GEngineMemoryInit.MeshStatsPoolSize));
    CTBaseSingleton<CConsole>::Get().AddInput(new CConsoleVariable("MeshPhysicalMemoryRatio", GEngineMemoryInit.MeshPhysicalMemoryRatio));
    CTBaseSingleton<CConsole>::Get().AddInput(new CConsoleVariable("HiresTextureMemory", GEngineMemoryInit.HiresTextureMemory));
    CTBaseSingleton<CConsole>::Get().AddInput(new CConsoleVariable("PhysicsMeshPoolSize", GEngineMemoryInit.PhysicsMeshPoolSize));
    CTBaseSingleton<CConsole>::Get().AddInput(new CConsoleVariable("AnimationPoolSize", GEngineMemoryInit.AnimationPoolSize));
    CTBaseSingleton<CConsole>::Get().AddInput(new CConsoleVariable("ClothPoolSize", GEngineMemoryInit.ClothPoolSize));
    if (CAFile::PathExists(L"default_userst.ini"))
        CTBaseSingleton<CConsole>::Get().RunScript(L"default_userst.ini");
    if (g_bExecuteUserSettingsFile)
        CTBaseSingleton<CConsole>::Get().RunScript(L"userst.ini");
}
// Naming (NF506 item 2, F505-2): the stand-in public static `Instance` (?Instance@?$CTBaseSingleton@VCConsole@@@@2V?$CCountedPointer@VCConsole@@@@A)
// respelled onto the datum 0x013CAA40's PDB name, the private static ?PClass@?$CTBaseSingleton@VCConsole@@@@0V?$CCountedPointer@VCConsole@@@@A
// (Ego_d carved name; the shared CTBaseSingleton header's member). Bytes unchanged.
