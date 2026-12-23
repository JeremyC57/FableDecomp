// CTCInGameMenu::~CTCInGameMenu() -- in-game (pause) menu destructor: unregister, delete the menu components, clear the dialog pointers, tidy the front end, then the members in reverse and the CTCBase base
// Leaf: ??1CTCInGameMenu@@UAE@XZ
// Inline-budget: __declspec(noinline) through FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE -- retail calls the map<CWideString,bool> tree
//   destructor COMDAT 0x00485E45 from the implicit member destructor; recheck_final.log RELOCATION_MATCH PASS.
// Retail 0x0047E07F, 263 bytes (size-optimised TU: `#pragma optimize("s", on)`; `and dword ptr [m],0`, `pop ecx`
// after free). Only caller: the deleting destructor 0x004861C6 (vtable 0x01236804 is stored first).
// Callees: CTCBase::RemoveFromGlobalTCs 0x00686DF0; the components' virtual deleting destructor (slot 0, `push 1`);
// vector<CComponent*>::erase(first, last) 0x00485AA7 (manifest "CGuiControlListBox::SelectEntryFromData" is
// propagated); CManager::GetInstance 0x0041E5F2 (__fastcall) and its virtual slots 6 (+0x18), 29 (+0x74)
// and 37 (+0x94) (names unknown, as in the landed CTCInventoryTrade::DeleteComponents 0x0059C8AE); the global
// front-end node list 0x013B8A98 clear 0x004855A3; member destructors: map<CWideString,bool> 0x00485E45,
// vector<CCharString> 0x00414EA0 (x2), vector<CEnginePrimitiveHandle> 0x00440C40 (x2), vector<CWideString>
// 0x00412130; free 0x00BFEA14 for the POD vectors; CTCBase::~CTCBase 0x00686830 (tail jump).
// Layout: Ego_r.pdb CTCInGameMenu with 12-byte retail STLport vectors (engine/CTCInGameMenu.h uses the PDB's
// 16-byte vectors, so every member past +0x28 sits lower in retail; local model): PDef +0x10, FileNames +0x28,
// FileTimes +0x34, PrimitiveHandles +0x40, MenuPrimitiveHandles +0x4C, Components +0x58, FileRegionNames +0x78,
// FileRegionMiniMapNames +0x84, FilePlayTimes +0x90, the two video-option dialogs +0xB0/+0xB4, Signatures +0xE0.
// Shape: STLport size() as an inline `_M_finish - _M_start` (finish loaded first) and operator[] through begin();
// the components are cleared through an inline `clear() { erase(begin(), end()); }` (end() read through the vector
// pointer in edi; a direct `erase(begin(), end())` re-reads it through `this`); the POD vector dtors are
// `__forceinline` `if (start) free(start)`; the CDefPointer dtor zeroes inside its null test.
#define FABLE_RETAIL_CTCBASE
#include "fable_compiler.h"
#include "engine/CTCBase.h"
class CCharString; class CEnginePrimitivePrepareInfo; enum ETCInterfaceType;
#pragma optimize("s", on)
extern "C" void __cdecl free(void* block);         // 0x00BFEA14

class CThing;
template <class T> struct CPODVector {             // STLport vector of a trivial type (12 bytes)
    T* _M_start;
    T* _M_finish;
    T* _M_end_of_storage;
    FABLE_FORCEINLINE ~CPODVector()
    {
        if (_M_start)
            free(_M_start);
    }
    T* begin() { return _M_start; }
    T* end() { return _M_finish; }
    unsigned long size() const { return _M_finish - _M_start; }
    T& operator[](unsigned long n) { return *(begin() + n); }
    T* erase(T* first, T* last);                   // 0x00485AA7 (vector<CComponent*>)
    void clear() { erase(begin(), end()); }
};
// Name fix (agentNF54): the local CWideString-vector stand-in and the local std::vector<CCharString> specialisation replaced by
//   the shared stlport/fable_containers.h + fable_string.h: FileNames is std::vector<CWideString> (Ego_r.pdb member type), whose
//   destructor 0x00412130 is ??1?$vector@VCWideString@@V?$allocator@VCWideString@@@std@@@std@@QAE@XZ (Ego_r + FableWin; landed row
//   0x00412130; was ??1CWideStringVector@@QAE@XZ); both STLport vector destructors are out of line in this TU
//   (FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE: 0x00412130, and 0x00414EA0 ~vector<CCharString> as before).
// NF61 (round 7, q10565): the local map<CWideString,bool> stand-in CSignatureMap is replaced by the stlport/fable_map.h map
//   (Ego_r.pdb member type) with FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE: its implicit destructor calls the tree destructor
//   COMDAT 0x00485E45 (??1?$_Rb_tree@VCWideString@@...@QAE@XZ, NF58's entry spelling, also bound by the landed 0x005954AD). The
//   stand-in's fourth word stays as the explicit pad before PMousePointer +0xF0 (the landed layout).
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "stlport/fable_map.h"
struct CPrimitiveHandleVector {                    // vector<CEnginePrimitiveHandle>
    void* _M_start; void* _M_finish; void* _M_end_of_storage;
    ~CPrimitiveHandleVector();                     // 0x00440C40
};
class CDateAndTime { public: long Words[4]; };
class CInventoryDef { public:
    virtual void v00();
    virtual void Destroy();                        // slot 1 (+0x04)
    long RefCount;                                 // +0x04
    void Release()
    {
        if (--RefCount == 0)
            Destroy();
    }
};
struct CDefPointer {                               // CDefPointer<CInventoryDef const>
    CInventoryDef* Object;
    FABLE_FORCEINLINE ~CDefPointer()
    {
        if (Object) {
            Object->Release();
            Object = 0;
        }
    }
};

namespace NUISystem {
class CComponent { public:
    virtual ~CComponent();
};
class CManager { public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void Slot06();                         // +0x18
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void Slot29();                         // +0x74
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void Slot37();                         // +0x94
    static CManager* __fastcall GetInstance();   // 0x0041E5F2
};
}
struct CNodeList {
    void* m_pHead;
    void clear();                                  // 0x004855A3
};
extern CNodeList g_frontEndNodeList;               // 0x013B8A98
struct CYesNo;


class CTCInGameMenu : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCInGameMenu();
    virtual void OnCreate();
    virtual void DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo &);
    virtual void GlobalUpdate(bool);
             // vtable 0x01236804
public:
    bool InGameMenuOpen;                           // +0x0c
    CDefPointer PDef;                              // +0x10
    long GlobalDefIndex;                           // +0x14
    long ActiveScreen;                             // +0x18
    long ItemCount;                                // +0x1c
    long ItemHighlightIndex;                       // +0x20
    long ItemTopIndex;                             // +0x24
    std::vector<CWideString> FileNames;            // +0x28
    CPODVector<CDateAndTime> FileTimes;            // +0x34
    CPrimitiveHandleVector PrimitiveHandles;       // +0x40
    CPrimitiveHandleVector MenuPrimitiveHandles;   // +0x4c
    CPODVector<NUISystem::CComponent*> Components; // +0x58
    long LoadGameIndex;                            // +0x64
    double CurStartPauseTime;                      // +0x68
    double AccumulativePausedTime;                 // +0x70
    std::vector<CCharString> FileRegionNames;             // +0x78
    std::vector<CCharString> FileRegionMiniMapNames;      // +0x84
    CPODVector<long> FilePlayTimes;                // +0x90
    double LastRenderTime;                         // +0xa0
    bool OpenInventory;                            // +0xa8
    CYesNo* m_pOKDialog;                           // +0xac
    CYesNo* PVideoOptionsNotAcceptedDialog;        // +0xb0
    CYesNo* PVideoOptionsChangedDialog;            // +0xb4
    long SaveGameToLoad;                           // +0xb8
    double VideoChangesTimer;                      // +0xc0
    long SaveGameIndex;                            // +0xc8
    long FramesToWaitToSave;                       // +0xcc
    NUISystem::CComponent* PSaveInProgress;        // +0xd0
    double SaveInProgressTime;                     // +0xd8
    std::map<CWideString, bool> Signatures;        // +0xe0
    unsigned char _padEC[4];                       // +0xec
    NUISystem::CComponent* PMousePointer;          // +0xf0
    CYesNo* PYesNo;                                // +0xf4
};

CTCInGameMenu::~CTCInGameMenu()
{
    RemoveFromGlobalTCs();
    for (unsigned long i = 0; i < Components.size(); ++i)
        delete Components[i];
    Components.clear();
    PVideoOptionsNotAcceptedDialog = 0;
    PVideoOptionsChangedDialog = 0;
    NUISystem::CManager::GetInstance()->Slot06();
    NUISystem::CManager::GetInstance()->Slot29();
    g_frontEndNodeList.clear();
    NUISystem::CManager::GetInstance()->Slot37();
}