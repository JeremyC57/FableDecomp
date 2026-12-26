// CStartupDefinitionManager::InitAndCompilePlatformSpecific(bool) -- build the PC front-end header list (bank-directory headers, Data\Defs front-end defs; the test front-end def or the PC front-end/config/controller set) and the def list to compile, register the five startup definition types with their creators, hand both lists to the definition manager and run the base InitAndCompile
// Callee name (sweep1, 2026-10-25): 0x0041A080 is ?GetDefDir@NResourceDirectoryNames@@YI?AVCWideString@@XZ (Ego_r.pdb / FableWin.pdb, landed under that name); the earlier GetDefsDirectory spelling had no PDB source.
// Leaf: ?InitAndCompilePlatformSpecific@CStartupDefinitionManager@@QAEX_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004336BC, 1505 bytes, `ret 4`; size-optimised TU with an ebp frame (#pragma optimize("s", on) + ("y", off)).
// Callees: CWideString(const unsigned short*) 0x0099B6B0 / dtor 0x0099B510, the bank directory 0x009A76A0 and defs directory "Data\Defs\" 0x0041A080
//   (__fastcall, hidden result in ecx), operator+(const CWideString&, const CWideString&) 0x0099BE70 / (const CWideString&, const unsigned short*)
//   0x0099BF30 (__fastcall, hidden result in ecx), vector<CWideString>::push_back 0x004128A0 / dtor 0x00412130 / operator= 0x00433DF0,
//   CCharString(const char*, long) 0x0099EBF0 / copy 0x0099EC30 / dtor 0x0099EAE0, CDefinitionManager::AddDefinitionType 0x009B0AC0,
//   CDefinitionManager::Compile 0x009B08C0; creators 0x00434540 / 0x004343F0 / 0x00433670 / 0x00432180 / 0x00434660.
// Naming (naming wave 24, labels_chunk691): 0x009B08C0 is Ego_r ?Compile@CDefinitionManager@@QAEXXZ (was InitAndCompile), 0x009A76A0
//   ?GetHeaderDir@NBankFileManager@@YI?AVCWideString@@XZ (was GetBankDirectory), the lists are std::vector<CWideString> (FableWin
//   push_back / ~vector / operator=; was a CWideStringVector stand-in) under the PDB member names SymbolPathList / CompilePathList.
#pragma optimize("s", on)
#pragma optimize("y", off)
class CDefClassInit;

class CWideString {
public:
    unsigned short* m_pData;
    CWideString(const unsigned short* text);                  // 0x0099B6B0
    ~CWideString();                                    // 0x0099B510
};
CWideString __fastcall operator+(const CWideString& left, const CWideString& right);   // 0x0099BE70
CWideString __fastcall operator+(const CWideString& left, const unsigned short* right);       // 0x0099BF30
namespace NBankFileManager { CWideString __fastcall GetHeaderDir(); }                 // 0x009A76A0
namespace NResourceDirectoryNames { CWideString __fastcall GetDefDir(); }             // 0x0041A080

class CCharString {
public:
    void* m_pStringData;
    CCharString(const char* text, long length = -1);   // 0x0099EBF0
    CCharString(const CCharString& other);             // 0x0099EC30
    ~CCharString();                                    // 0x0099EAE0
};
namespace std {
template <class _Tp> class allocator { };
template <class _Tp, class _Alloc = allocator<_Tp> > class vector {   // STLport vector (12 bytes)
public:
    _Tp* _M_start;
    _Tp* _M_finish;
    _Tp* _M_end_of_storage;
    vector() : _M_start(0), _M_finish(0), _M_end_of_storage(0) { }
    ~vector();                                         // 0x00412130
    void push_back(const _Tp& __x);                    // 0x004128A0
    vector<_Tp, _Alloc>& operator=(const vector<_Tp, _Alloc>& __x);   // 0x00433DF0
};
}
class CDefinitionManager;
typedef void* (*TDefCreator)();
struct SDefinitionType {
    CCharString Name;
    TDefCreator Creator;
    SDefinitionType(const CCharString& name, TDefCreator creator) : Name(name), Creator(creator) { }
};
// Naming (NF487 gen): 0x00434660 ?Alloc@CConfigOptionsDefaultsDef@@SIPAVCDefClassBase@@XZ (was ?CreateConfigOptionsDefaultsDef@@YAPAXXZ, STATIC+ADDR); 0x00432180 ?Alloc@CControlsDef@@SIPAVCDefClassBase@@XZ (was ?CreateControlSchemeDef@@YAPAXXZ, STATIC+ADDR); 0x004343F0 ?Alloc@CEngineDef@@SIPAVCDefClassBase@@XZ (was ?CreateEngineDef@@YAPAXXZ, STATIC+ADDR); 0x00434540 ?Alloc@CEngineVideoOptionsDef@@SIPAVCDefClassBase@@XZ (was ?CreateEngineVideoOptionsDef@@YAPAXXZ, STATIC+ADDR)
class CDefClassBase;  // NF481: forward declaration
class CEngineVideoOptionsDef { public: static CDefClassBase * __fastcall Alloc(void); };  /* NF481: PDB declaration (bodiless, r3) */                   // 0x00434540
class CEngineDef { public: static CDefClassBase * __fastcall Alloc(void); };  /* NF481: PDB declaration (bodiless, r3) */                               // 0x004343F0
void* CreateUIDef();                                   // 0x00433670
class CControlsDef { public: static CDefClassBase * __fastcall Alloc(void); };  /* NF481: PDB declaration (bodiless, r3) */                        // 0x00432180
class CConfigOptionsDefaultsDef { public: static CDefClassBase * __fastcall Alloc(void); };  /* NF481: PDB declaration (bodiless, r3) */                // 0x00434660

class CDefinitionManager {
public:
    virtual ~CDefinitionManager();
    unsigned char _pad04[0x40 - 0x04];
    std::vector<CWideString> SymbolPathList;           // +0x40
    std::vector<CWideString> CompilePathList;          // +0x4c
    unsigned char _pad58[0xf0 - 0x58];
    // Naming (NF439 gen, 2026-11-25): callee 0x009B0AC0 binds its PDB spelling ?AddDefClass@CDefinitionManager@@QAEXABVCDefClassInit@@@Z (T1 target; was ?AddDefinitionType@CDefinitionManager@@QAEXABUSDefinitionType@@@Z).
    void AddDefClass(CDefClassInit const& type);
    void Compile();                                    // 0x009B08C0
};
class CStartupDefinitionManager : public CDefinitionManager {
public:
    void InitAndCompilePlatformSpecific(bool testFrontEnd);
};

void CStartupDefinitionManager::InitAndCompilePlatformSpecific(bool testFrontEnd)
{
    std::vector<CWideString> headers;
    std::vector<CWideString> defs;
    CWideString platform(L"pc\\");
    headers.push_back(NBankFileManager::GetHeaderDir() + platform + L"textures.h");
    headers.push_back(NBankFileManager::GetHeaderDir() + L"fonts.h");
    headers.push_back(NBankFileManager::GetHeaderDir() + platform + L"front_end_bank.h");
    headers.push_back(NBankFileManager::GetHeaderDir() + platform + L"particles_frontend.h");
    headers.push_back(NResourceDirectoryNames::GetDefDir() + L"FrontEndDefs\\engine.def");
    headers.push_back(NResourceDirectoryNames::GetDefDir() + L"FrontEndDefs\\engine_video_options.def");
    headers.push_back(NResourceDirectoryNames::GetDefDir() + L"FrontEndDefs\\front_end.def");
    headers.push_back(NResourceDirectoryNames::GetDefDir() + L"ui_types.h");
    headers.push_back(NResourceDirectoryNames::GetDefDir() + L"ui_dialogs.def");
    if (testFrontEnd) {
        headers.push_back(NResourceDirectoryNames::GetDefDir() + L"FrontEndDefs\\frontend_test.def");
    } else {
        headers.push_back(NResourceDirectoryNames::GetDefDir() + L"FrontEndDefs\\pc_frontend.def");
        headers.push_back(NResourceDirectoryNames::GetDefDir() + L"config_options_defaults.def");
        headers.push_back(NResourceDirectoryNames::GetDefDir() + L"controller_def.h");
        headers.push_back(NResourceDirectoryNames::GetDefDir() + L"keyboard_keys.h");
        headers.push_back(NResourceDirectoryNames::GetDefDir() + L"pc_controls.def");
    }
    defs.push_back(NResourceDirectoryNames::GetDefDir() + L"FrontEndDefs\\engine.def");
    defs.push_back(NResourceDirectoryNames::GetDefDir() + L"FrontEndDefs\\engine_video_options.def");
    defs.push_back(NResourceDirectoryNames::GetDefDir() + L"FrontEndDefs\\front_end.def");
    defs.push_back(NResourceDirectoryNames::GetDefDir() + L"ui_dialogs.def");
    if (testFrontEnd) {
        defs.push_back(NResourceDirectoryNames::GetDefDir() + L"FrontEndDefs\\frontend_test.def");
    } else {
        defs.push_back(NResourceDirectoryNames::GetDefDir() + L"FrontEndDefs\\pc_frontend.def");
        defs.push_back(NResourceDirectoryNames::GetDefDir() + L"pc_controls.def");
        defs.push_back(NResourceDirectoryNames::GetDefDir() + L"config_options_defaults.def");
    }
    AddDefClass(*(CDefClassInit const*)&(SDefinitionType("ENGINE_VIDEO_OPTIONS", reinterpret_cast<void * (__cdecl *)()>(&CEngineVideoOptionsDef::Alloc))));
    AddDefClass(*(CDefClassInit const*)&(SDefinitionType("ENGINE", reinterpret_cast<void * (__cdecl *)()>(&CEngineDef::Alloc))));
    AddDefClass(*(CDefClassInit const*)&(SDefinitionType("UI", CreateUIDef)));
    AddDefClass(*(CDefClassInit const*)&(SDefinitionType("CONTROL_SCHEME", reinterpret_cast<void * (__cdecl *)()>(&CControlsDef::Alloc))));
    AddDefClass(*(CDefClassInit const*)&(SDefinitionType("CONFIG_OPTIONS_DEFAULTS_DEF", reinterpret_cast<void * (__cdecl *)()>(&CConfigOptionsDefaultsDef::Alloc))));
    SymbolPathList = headers;
    CompilePathList = defs;
    Compile();
}