// CDefinitionManager::AddDefClass(const CDefClassInit& init) -- register a def class: show "Add Def Class" progress, build its class info
// (name + factory, empty instance list), add it under the CRC of the name to the class-info vector map and re-sort it; when defs are being
// compiled or not yet loaded, instantiate the "NULLDEF_<class>" default def, load the class's first instance and persist it with a
// clear-mode context.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009B0AC0, length 404 bytes, `ret 4`.
// Callees: CCharString 0x0099EBF0 / 0x0099E4B0 / 0x0099EC30 / 0x0099EAE0 / operator= 0x0099EFB0; DisplayProgress 0x009E9F40 (__fastcall);
// CCRC::Calc 0x004014A0 (__fastcall); STLport vector<unsigned long> copy ctor 0x00535470 (manifest "Std_Vector_Construct_Copy"); class-info
// vector push_back 0x009B9170; std::sort over the 24-byte pairs 0x009B9490 (manifest "Heap_MakePriority_24byte"); free 0x00BFEA14;
// operator+(const char*, const CCharString&) 0x0099F690 (__fastcall, hidden result in ecx); InstantiateDef 0x009ADC90; class-info lookup
// 0x009AD2E0 (GetPDefClassInfo) (manifest "CFactionDatabase::FindFactionBySymbolName" is wrong); LoadDef 0x009AD6E0; CPersistContext::InitClearMode
// 0x009BAA70; def slot 18 (+0x48) persist, slot 1 release. Globals: bytes 0x0138E189 / 0x013CA7D8 (descriptive names).
// Layout (retail offsets): class-info CVectorMap at +0x78 (vector, compare byte +0xc, unsorted flag +0xd), InstantiatedDefs at
// +0xa4 (landed 0x009ADA90 model); CDefClassInfo {Name, Create, vector<unsigned long> Instances} = 0x14, pair with the CRC key = 0x18.
// Shape: the progress text is an IMPLICIT const char* -> CCharString conversion (built before the other arguments are pushed; the explicit
// temporary is built after); the map's Add (sets the flag) and Sort (re-reads it) are separate forceinline members so the flag is stored and
// re-tested; CCharString's GetAsCharArray/GetLength (fable_string.h) test for a null string first; CDefClassInfo assigns Create then Name in
// its ctor body (an init-list Create is stored before the vector zeroes).
// Leaf: ?AddDefClass@CDefinitionManager@@QAEXABVCDefClassInit@@@Z
#define FABLE_RETAIL_CVECTORMAP_INSERT
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
CCharString __fastcall operator+(const char* left, const CCharString& right);   // 0x0099F690
namespace NProgressDisplay { void __fastcall DisplayProgress(const CCharString&, float, bool, bool); }   // 0x009E9F40   // 0x009E9F40
struct CCRC { static unsigned long __fastcall Calc(unsigned long seed, const void* data, unsigned long length); };   // 0x004014A0
class CDefClassBase;
typedef CDefClassBase* (*TDefCreateFn)();
class CDefClassInit { public:
    CCharString Name;                                  // +0
    TDefCreateFn Create;                               // +4
};
class CDefClassBase { public:
    virtual void v00();
    virtual void Release();                            // slot 1
    virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void Persist(class CPersistContext& context);   // slot 18 (+0x48)
    long RefCount;                                     // +4
};
struct CDefPointer {
    CDefClassBase* Object;
    CDefPointer(const CDefPointer& other) : Object(other.Object)
    {
        if (Object)
            Object->RefCount = Object->RefCount + 1;
    }
    ~CDefPointer()
    {
        if (--Object->RefCount == 0)
            Object->Release();
    }
    CDefClassBase* operator->() const { return Object; }
};
class CPersistContext { public:
    unsigned char _body[0x2c];
    void InitClearMode();                              // 0x009BAA70
};
struct CInstantiatedDefInfo {
    long ClassName;
    long InstantiationName;
    unsigned long ClassIndex;
    CDefPointer PDef;                                  // +0x0c
};
extern bool g_bLoadBinaryDefinitions;                             // 0x013CA7D8
class CDefinitionManager { public:
    class CDefClassInfo { public:                      // retail 0x14 bytes
        CCharString Name;                              // +0
        TDefCreateFn Create;                           // +4
        CArray<unsigned long> Instances;               // +8
        CDefClassInfo(const CDefClassInit& init) { Create = init.Create; Name = init.Name; }
    };
    unsigned char _pad00[0x78];
    CVectorMap<unsigned long, CDefClassInfo> DefClassInfo;   // +0x78
    unsigned char _pad88[0xa4 - 0x88];
    CInstantiatedDefInfo** InstantiatedDefs;           // +0xa4 CArray start
    protected: bool InstantiateDef(const CCharString& className, const CCharString& instantiationName, bool a); public:   // 0x009ADC90
    protected: const CDefClassInfo* GetPDefClassInfo(const CCharString& name) const; public:   // 0x009AD2E0
    protected:
    static bool CreateChecksums;                       // 0x0138E189
    void LoadDef(unsigned long globalIndex) const;   // 0x009AD6E0 ?LoadDef@CDefinitionManager@@IBEXK@Z (Ego_r.pdb + FableWin.pdb, protected const; name-fix 2026-11-12)
public:           // 0x009AD6E0
    CDefPointer GetPDefFromGlobalIndex(unsigned long globalIndex)
    {
        LoadDef(globalIndex);
        return InstantiatedDefs[globalIndex]->PDef;
    }
    void AddDefClass(const CDefClassInit& init);
};

void CDefinitionManager::AddDefClass(const CDefClassInit& init)
{
    NProgressDisplay::DisplayProgress("Add Def Class", -1.0f, false, false);
    CDefClassInfo info(init);
    DefClassInfo.Insert(CCRC::Calc(0, init.Name.GetAsCharArray(), init.Name.GetLength()), info);
    DefClassInfo.Update();
    if (CreateChecksums || !g_bLoadBinaryDefinitions) {
        CCharString nullName = "NULLDEF_" + init.Name;
        InstantiateDef(init.Name, nullName, false);
        // The first index is read through the vector's first word: Instances[0] leaves an `add eax,8` that Fable.exe does not have.
        CDefPointer def = GetPDefFromGlobalIndex(**reinterpret_cast<unsigned long* const*>(&GetPDefClassInfo(init.Name)->Instances));
        CPersistContext context;
        context.InitClearMode();
        def->Persist(context);
    }
}