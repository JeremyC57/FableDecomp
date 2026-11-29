// CTCInventory::DeleteMenuComponents() -- tear down the open inventory screen: base clean-up, clear the edit boxes, close the screen-specific menu, then (if a screen was open) delete every menu component except the two persistent ones, keep only those two, reset the UI manager and the global list registry, and mark no screen open
// Leaf: DeleteMenuComponents
// Naming wave 18: the interface-presence stand-in CPresenceBits is std::bitset<274> (STLport 4.6); its test is ?test@?$bitset@$0BBC@@std@@QBE_NI@Z (name-only).
// Shape: case 3 fetches components 0x13 and 0x12 and discards them (`HasTC(t) ? FindTCInline(t) : 0` into unused locals):
//   only the two bitset::test calls survive, but through the thing pointer held in eax as retail (a bare discarded HasTC
//   loads ecx and adds 20h); the CVectorMap LowerBound instantiation is defined in this TU (noinline).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00587A41, 338 bytes, plain `ret`. Size TU with a frame pointer:
//   `#pragma optimize("y", off)` + `("s", on)` (`leave`, the switch as a `dec eax` chain).
// Callees: this-calls 0x00556470 and 0x00582414(0) (unnamed CTCInventory helpers), the edit-box list clear @ 0x00592BA7,
//   CTCInventory::ClosePCScoreboard @ 0x00584AF6 / ClosePCMapMenu @ 0x00584FE3 / ClosePCInventoryMenu @ 0x00584B42 (landed),
//   std::bitset<>::test @ 0x00410DE0 and CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound @ 0x0040F020 (inlined
//   GetInterface, type 0xC6), the 0xC6 component's 0x0047DBB8(1), vector<CComponent*>::erase(first, last) @ 0x00485AA7,
//   push_back @ 0x00486024, NUISystem::CManager::GetInstance @ 0x0041E5F2 and its virtual slots 37 (+0x94) / 29 (+0x74),
//   the global list registry @ 0x013B8A98's clear @ 0x004855A3, the components' scalar deleting destructor (slot 0).
// Layout: retail CTCInventory (12-byte vectors): Components +0x0C, EditBoxes +0x144, the two persistent components
//   +0x214 / +0x218, the open screen +0x21C; retail CThing bitset +0x20, interface map +0x44.
#include "fable_compiler.h"
#pragma optimize("y", off)
#pragma optimize("s", on)

class CTCBase;
namespace std {                                                       // STLport 4.6 <bitset>: _Base_bitset<9> words + bitset<274>
template <unsigned int _Nb> class bitset { public:
    // the row lays the 9 words (36 bytes) out itself: the stand-in was an empty class
    bool test(unsigned int __pos) const;                            // 0x00410DE0 ?test@?$bitset@$0BBC@@std@@QBE_NI@Z
};
}
// agentNF15: the stand-in CInterfaceMap struct is the explicit specialisation of CVectorMap<ETCInterfaceType, CTCBase*> (the landed
//   0x0074EE90 idiom); 0x0040F020 is its LowerBound (NF14 / established spelling).
enum ETCInterfaceType { };
namespace std { template <class T1, class T2> struct pair { T1 first; T2 second; }; }
template <class K, class V> class CKeyPairCompareLess;
template <class K, class V, class C> class CVectorMap;
template <> class CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > { public:
    typedef std::pair<ETCInterfaceType, CTCBase*> value_type;
    value_type* _M_start;                                   // +0x00 (the STLport vector)
    value_type* _M_finish;                                  // +0x04
    value_type* LowerBound(const ETCInterfaceType& key);    // 0x0040F020
};
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
#pragma auto_inline(off)
// Same-TU body of the CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound instantiation (a template member, compiled in the
// caller's TU): binary search for the first entry whose type is not below the key read through the pointer.
__declspec(noinline) CInterfaceMap::value_type* CInterfaceMap::LowerBound(const ETCInterfaceType& key)
{
    value_type* it = _M_start;
    long count = _M_finish - _M_start;
    while (count > 0) {
        long half = count / 2;
        if (it[half].first < key) {
            it += half + 1;
            count -= half + 1;
        } else
            count = half;
    }
    return it;
}
#pragma auto_inline(on)

class CThing {
public:
    unsigned char _pad00[0x20];
    std::bitset<274> present;                                  // +0x20 std::bitset of interface types
    unsigned char _pad21[0x44 - 0x21];
    CInterfaceMap m_interfaces;                             // +0x44
    bool HasTC(long type) { return present.test(type); }
    // Inline component find (lower bound + not-found -> end), the shape of a fully-inlined GetTC: with its result unused
    // VC7.1 deletes the search but keeps the thing pointer it loaded for it (`mov eax,[esi+4]` / `lea ecx,[eax+20h]`).
    CTCBase* FindTCInline(long type)
    {
        CInterfaceMap::value_type* it = m_interfaces._M_start;
        long count = m_interfaces._M_finish - m_interfaces._M_start;
        while (count > 0) {
            long half = count / 2;
            if (it[half].first < type) { it += half + 1; count -= half + 1; } else count = half;
        }
        if (it == m_interfaces._M_finish || type < it->first) it = m_interfaces._M_finish;
        return it->second;
    }
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** ppOut, long interfaceType)
    {
        if (present.test(interfaceType)) {
            ETCInterfaceType type = (ETCInterfaceType)interfaceType;
            CInterfaceMap* map = &m_interfaces;
            CInterfaceMap::value_type* it = map->LowerBound(type);
            *ppOut = (T*)((it == map->_M_finish || interfaceType < it->first) ? map->_M_finish : it)->second;
            return true;
        }
        return false;
    }
};
struct CTCInterfaceC6 {
};

namespace NUISystem {
class CComponent { public:
    virtual ~CComponent();                                  // slot 0 (scalar deleting destructor)
};
class CManager { public:
    virtual void m00(); virtual void m01(); virtual void m02(); virtual void m03(); virtual void m04();
    virtual void m05(); virtual void m06(); virtual void m07(); virtual void m08(); virtual void m09();
    virtual void m10(); virtual void m11(); virtual void m12(); virtual void m13(); virtual void m14();
    virtual void m15(); virtual void m16(); virtual void m17(); virtual void m18(); virtual void m19();
    virtual void m20(); virtual void m21(); virtual void m22(); virtual void m23(); virtual void m24();
    virtual void m25(); virtual void m26(); virtual void m27(); virtual void m28();
    virtual void Reset_slot29();                            // slot 29 (+0x74)
    virtual void m30(); virtual void m31(); virtual void m32(); virtual void m33(); virtual void m34();
    virtual void m35(); virtual void m36();
    virtual void Clear_slot37();                            // slot 37 (+0x94)
    static CManager* __fastcall GetInstance();              // 0x0041E5F2
};
}
using NUISystem::CComponent;
using NUISystem::CManager;

struct CListRegistry { void clear(); };                     // 0x004855A3
extern CListRegistry g_ListRegistry;                        // 0x013B8A98

template <class T> struct CRetailVector {                   // STLport vector (12 bytes)
    T* _M_start;
    T* _M_finish;
    T* _M_end_of_storage;
    T* begin() { return _M_start; }
    T* end() { return _M_finish; }
    unsigned long size() const { return _M_finish - _M_start; }
    T& operator[](unsigned long n) const { return _M_start[n]; }
    T* erase(T* first, T* last);                            // 0x00485AA7
    void push_back(const T& x);                             // 0x00486024
    void clear() { erase(begin(), end()); }
};
struct CEditBoxList { void clear(); };                      // 0x00592BA7

// Naming (NF487 gen): 0x00556470 ?Cancel@CRedefinerList@NUISystem@@SIXXZ (was ?BaseDeleteMenuComponents@CTCInventory@@QAEXXZ, STATIC+M2F)
namespace NUISystem { class CRedefinerList { public: static void __fastcall Cancel(void); }; }  // NF481: PDB declaration (bodiless, r3)
class CTCInventory { public:
    void*         __vftable;                                // +0x00
    CThing*       ParentThing;                              // +0x04 CTCBase
    unsigned char _pad008[0x4];
    CRetailVector<CComponent*> Components;                  // +0x0C
    unsigned char _pad018[0x144 - 0x18];
    CEditBoxList  EditBoxes;                                // +0x144
    unsigned char _pad148[0x214 - 0x148];
    CComponent*   PBackground;                              // +0x214
    CComponent*   PMousePointer;                            // +0x218
    long          CurrentScreen;                            // +0x21C

    void BaseDeleteMenuComponents();                        // 0x00556470
    void DeactivateAllEditBoxes(bool value);                // 0x00582414 (NF306: Ego_r + FableWin ?DeactivateAllEditBoxes@CTCInventory@@QAEX_N@Z; was ClearHighlights(long))
    void ClosePCScoreboard();                               // 0x00584AF6
    void ClosePCMapMenu();                                  // 0x00584FE3
    void ClosePCInventoryMenu();                            // 0x00584B42
    void Nothing() { }
    void DeleteMenuComponents();
};

// Naming (NF438 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x0047DBB8 ?CloseInGameMenuPC@CTCInGameMenu@@QAEX_N@Z (was ?Close@CTCInterfaceC6@@QAEX_N@Z)
class CTCInGameMenu { public: void CloseInGameMenuPC(bool); };
void CTCInventory::DeleteMenuComponents()
{
    NUISystem::CRedefinerList::Cancel();
    DeactivateAllEditBoxes(false);
    EditBoxes.clear();
    switch (CurrentScreen) {
    case 1:
        Nothing();
        break;
    case 3: {
        ClosePCInventoryMenu();
        CTCBase* p13 = ParentThing->HasTC(0x13) ? ParentThing->FindTCInline(0x13) : 0;
        CTCBase* p12 = ParentThing->HasTC(0x12) ? ParentThing->FindTCInline(0x12) : 0;
        break;
    }
    case 4: {
        CThing* thing = ParentThing;
        CTCInterfaceC6* menu;
        if (thing->GetInterface(&menu, 0xc6))
            reinterpret_cast<CTCInGameMenu*>(menu)->CloseInGameMenuPC(true);
        break;
    }
    case 6:
        ClosePCMapMenu();
        break;
    case 8:
        ClosePCScoreboard();
        break;
    }
    if (CurrentScreen != 0) {
        for (unsigned long i = 0; i < Components.size(); ++i) {
            CComponent* component = Components[i];
            if (component != PBackground && component != PMousePointer)
                delete component;
        }
        Components.clear();
        Components.push_back(PBackground);
        Components.push_back(PMousePointer);
        CManager::GetInstance()->Clear_slot37();
        CManager::GetInstance()->Reset_slot29();
        g_ListRegistry.clear();
    }
    CurrentScreen = 0;
}