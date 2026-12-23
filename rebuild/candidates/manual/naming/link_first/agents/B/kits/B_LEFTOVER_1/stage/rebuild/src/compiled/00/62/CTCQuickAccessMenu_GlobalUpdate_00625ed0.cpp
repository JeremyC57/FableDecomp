// CTCQuickAccessMenu::GlobalUpdate(bool) -- tear the menu down once it is quitting, else arm Quitting when the game leaves the menu's mode
// Leaf: ?GlobalUpdate@CTCQuickAccessMenu@@UAEX_N@Z
// Pick-any: ?clear@?$_List_base@PAVCList@NUISystem@@V?$allocator@PAVCList@NUISystem@@@std@@@std@@QAEXXZ (home 0x004855A3) is unused here; the copy is byte for byte that of the landed row 0x005E41E0.
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Plan phase 2 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Naming wave 18: the global stand-in g_pPlayerGui (0x013B8790) is the private static CCountedPointer<CPlayerGui>
//   CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass, read through the inline static accessor Get() (name-only: the bytes are unchanged).
// Naming wave 18: the global stand-in g_pEngine (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00625ED0, length 569 bytes; vtable 0x01258B74 (CTCQuickAccessMenu) slot 26,
// the CTCBase GlobalUpdate(bool) slot (catalog name vfunc_26).
// Callees: CManager::GetInstance @ 0x0041E5F2 (slots +0x18, +0x74, +0x94, +0xa8, +0xa0), CRT free @ 0x00BFEA14,
// memmove @ 0x00BFEAE6, CTCBase::GetPlayerManager @ 0x00686D40, CPlayerManager::GetMainPlayer @ 0x00449970,
// CPlayer::RemoveMode @ 0x00634190, CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound @ 0x0040F020, the STLport
// _Rb_tree::_M_erase @ 0x00592BCE (catalog "LTextTreeWalkThrough::BuildTreeArray", propagated),
// CPlayerGui::SetSpecialAbilityButtonsAsDisplaying(bool, bool) @ 0x00437580.
// Globals: the quick-access node list @ 0x013B8A98 (an STLport list whose node allocator frees with the CRT free),
// the engine singleton @ 0x013B86A0, the player GUI @ 0x013B8790.
// Layout: Ego_r.pdb CTCQuickAccessMenu as in the landed ctor 0x006259E0 (Active +0x0c, the 12-byte Components vector
// +0x10, Quitting +0x1c). The interface-0x11 component carries two STLport sets at +0x1fc / +0x208 ({header, count}).
// Shape: Components.clear() as the STLport erase(begin(), end()) with a trivial pointer copy; the list clear and the two
// set clears are the inlined STLport bodies; the front-end counted result is released with the DecRef/GetRefCount pair.
// DEF55 (PRIORITY def53, 0x00592BCE): the two CTCInventory maps (Ego_r.pdb CTCInventory::ItemsMenuEntries / AssignedIcons,
//   map<long,NUISystem::CComponent *>, retail +0x1fc / +0x208) are the shared stlport/fable_map.h std::map (was the row-local CRbTree /
//   SRbNode with the made-up ?_M_erase@CRbTree@@QAEXPAUSRbNode@@@Z); FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY keeps _M_erase out of line,
//   so the TU calls the STLport ?_M_erase@?$_Rb_tree@JU?$pair@$$CBJPAVCComponent@NUISystem@@@std@@... COMDAT at 0x00592BCE.
//   GlobalUpdate is virtual (Ego_r + FableWin ?GlobalUpdate@CTCQuickAccessMenu@@UAEX_N@Z, the CTCBase slot 26): the self was the
//   non-virtual made-up QAEX_N spelling, and the row-local __vftable member becomes the compiler's vfptr (same +0x00).
// Name fix (agentNF5 2026-11-10): CPlayer::RemoveMode 0x00634190 takes EPlayerMode (?RemoveMode@CPlayer@@QAEXW4EPlayerMode@@@Z, Ego_r.pdb / FableWin.pdb), was long.
enum EPlayerMode;                                  // MS forward enum (CPlayer::RemoveMode 0x00634190 takes it)
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "stlport/fable_map.h"
#include <string.h>
#include <stdlib.h>

class CThing;
class CTCBase;

enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

struct CThingIface {                                        // CThing: interface bitset +0x20, interface map +0x44
    unsigned char _pad0[0x20];
    unsigned long m_presentBits[9];                         // +0x20
    CInterfaceMap m_interfaces;                             // +0x44
    bool HasTC(long type) const
    {
        if (m_presentBits[type >> 5] & (1UL << (type & 31)))
            return true;
        return false;
    }
    template <class T>
    FABLE_FORCEINLINE void GetInterface(long type, T** out)
    {
        if (HasTC(type)) {
            ETCInterfaceType key = (ETCInterfaceType)(type);
            CInterfaceMap* map = &m_interfaces;
            CInterfaceMap::value_type* it = map->LowerBound(key);
            *out = (T*)((it == map->end() || type < it->first) ? map->end() : it)->second;
        }
    }
};

#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CLIST
#define FABLE_RETAIL_PASS22_SLIDER_PROCESS_EVENT                 // CList::GPreviousSelected (0x013B8A98) is the protected static, read through its accessor
#include "fable_string.h"
#include "engine/NUISystem_CList.h"

// The tree's clear: STLport 4.6.2 _tree.h clear(), specialised here in a size-optimised region as the landed CTCQuickAccessMenu::Activate
// 0x00628000 does, so the TU's COMDAT copy is retail's /Os body at 0x00593235;
// the /O2 leaf below still expands it inline (retail 0x00625FF0 / 0x0062601F call _M_erase 0x00592BCE directly).
namespace std {
typedef pair<const long, NUISystem::CComponent*> QuickAccessComponentPair;
typedef _Rb_tree<long, QuickAccessComponentPair, _Select1st<QuickAccessComponentPair>,
                 less<long>, allocator<QuickAccessComponentPair> > QuickAccessComponentTree;
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
template<> inline void QuickAccessComponentTree::clear()
{
    if (_M_node_count != 0) {
        _M_erase(static_cast<_Rb_tree_node<QuickAccessComponentPair>*>(this->_M_header._M_data->_M_parent));
        this->_M_header._M_data->_M_left = this->_M_header._M_data;
        this->_M_header._M_data->_M_parent = 0;
        this->_M_header._M_data->_M_right = this->_M_header._M_data;
        _M_node_count = 0;
    }
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
}

struct CTC11 {                                              // the interface-0x11 component, CTCInventory (only its two maps are touched)
    unsigned char _pad0[0x1fc];
    std::map<long, NUISystem::CComponent*> ItemsMenuEntries;   // +0x1fc
    std::map<long, NUISystem::CComponent*> AssignedIcons;      // +0x208
};

struct CTCFC {                                              // the interface-0xfc component
    unsigned char _pad0[0xc];
    bool          m_flag0c;                                 // +0x0c
};


struct CRefCounted {
    virtual void v00();
    virtual void Destroy();                                 // slot 1
    long RefCount;                                          // +0x04
    void DecRef() { --RefCount; }
    long GetRefCount() const { return RefCount; }
    void Release()
    {
        DecRef();
        if (GetRefCount() == 0)
            Destroy();
    }
};
struct CCountedRef {
    CRefCounted* Data;
    ~CCountedRef() { if (Data) Data->Release(); }
};
struct CFrontEndData : CRefCounted { };

namespace NUISystem { class CManager { public:
    static CManager* __fastcall GetInstance();      // 0x0041E5F2
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void Refresh();                                 // +0x18
    virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();
    virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28();
    virtual void PopScreen();                               // +0x74
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36();
    virtual void ResetInput();                              // +0x94
    virtual void v38(); virtual void v39();
    virtual void SetScreenData(char* data, bool flag);      // +0xa0
    virtual void v41();
    virtual CCountedRef GetScreenData();                    // +0xa8
}; }

class CPlayer { public: void RemoveMode(EPlayerMode mode); };             // 0x00634190
// CPlayerManager: the shared model engine/CPlayerManager.h (Ego_r.pdb CPlayerManager; the five accessors declared
//   there with their retail addresses: GetPlayer 0x004498C0 / 0x00449910, GetMainPlayer 0x00449970 / 0x00449960,
//   GetMainPlayerNumber 0x00449700).
#include "engine/CCountedPointer.h"
template <class T> class CTBaseSingletonNoDefaultAlloc {              // the CRTP singleton base of CPlayerGui
    static CCountedPointer<T> PClass;                                // 0x013B8790 ?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A (private static)
public:
    static T& __fastcall Get() { return *PClass; }                   // Ego_r / FableWin ?Get@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@SIAAVCPlayerGui@@XZ (inline)
};
#include "engine/CPlayerManager.h"
        // 0x00449970
class CPlayerGui { public: void SetSpecialAbilityButtonsAsDisplaying(bool a, bool b); };   // 0x00437580

struct CGameState { unsigned char _pad[0x104]; long Mode; };
class CMainGameComponent {
protected:
    static CMainGameComponent* PMainGameComponent;      // 0x013B86A0 ?PMainGameComponent@CMainGameComponent@@1PAV1@A (protected static; ESTABLISHED_SPELLINGS)
public:
    static CMainGameComponent* __fastcall Get() { return PMainGameComponent; }   // Ego_r / FableWin ?Get@CMainGameComponent@@SIPAV1@XZ (inline)
private: public: unsigned char _pad[0x24]; CGameState* State; };

struct CRetailVector_Component {                            // retail std::vector, 12 bytes
    NUISystem::CComponent** _M_start;
    NUISystem::CComponent** _M_finish;
    NUISystem::CComponent** _M_end_of_storage;
    unsigned int size() const { return _M_finish - _M_start; }
    static NUISystem::CComponent** CopyPtrs(NUISystem::CComponent** first, NUISystem::CComponent** last,
                                            NUISystem::CComponent** result)
    {
        if (last == first)
            return result;
        int n = (char*)last - (char*)first;
        return (NUISystem::CComponent**)((char*)memmove(result, first, n) + n);
    }
    void erase(NUISystem::CComponent** first, NUISystem::CComponent** last)
    {
        _M_finish = CopyPtrs(last, _M_finish, first);
    }
    void clear() { erase(_M_start, _M_finish); }
};

class CTCBase
{
public:
    virtual void GlobalUpdate(bool);                        // Ego_r / FableWin ?GlobalUpdate@CTCBase@@UAEX_N@Z (slot 26; the vfptr at +0x00)
protected:
    CPlayerManager& GetPlayerManager();   // 0x00686D40
};

class CTCQuickAccessMenu : public CTCBase { public:                                 // vtable 0x01258B74
    CThingIface*            ParentThing;                    // +0x04
    bool                    ToBeRemoved;                    // +0x08
    bool                    IsInGlobalUpdateTCs;            // +0x09
    unsigned char           _pad0a[2];                      // +0x0a
    bool                    Active;                         // +0x0c
    CRetailVector_Component Components;                     // +0x10
    bool                    Quitting;                       // +0x1c
    virtual void GlobalUpdate(bool);                        // vfptr +0x00 (vtable 0x01258B74, slot 26)
};

void CTCQuickAccessMenu::GlobalUpdate(bool)
{
    if (Quitting) {
        for (unsigned int i = 0; i < Components.size(); ++i) {
            if (Components._M_start[i])
                delete Components._M_start[i];
        }
        Components.clear();
        NUISystem::CManager::GetInstance()->Refresh();
        NUISystem::CManager::GetInstance()->PopScreen();
        NUISystem::CList::GetPreviousSelected().clear();
        NUISystem::CManager::GetInstance()->ResetInput();
        Active = false;
        Quitting = false;
        GetPlayerManager().GetMainPlayer().RemoveMode((EPlayerMode)(0x24));
        CTC11* tc = 0;
        ParentThing->GetInterface(0x11, &tc);
        tc->ItemsMenuEntries.clear();
        tc->AssignedIcons.clear();
        NUISystem::CManager* source = NUISystem::CManager::GetInstance();
        NUISystem::CManager* target = NUISystem::CManager::GetInstance();
        target->SetScreenData((char*)source->GetScreenData().Data + 0x1a8, true);
        CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get().SetSpecialAbilityButtonsAsDisplaying(false, true);
        return;
    }
    if (Active) {
        CGameState* st = CMainGameComponent::Get()->State;
        if (st->Mode != 0 && st->Mode != 9)
            Quitting = true;
        CTCFC* tc;
        ParentThing->GetInterface(0xfc, &tc);
        if (tc && tc->m_flag0c)
            Quitting = true;
    }
}
