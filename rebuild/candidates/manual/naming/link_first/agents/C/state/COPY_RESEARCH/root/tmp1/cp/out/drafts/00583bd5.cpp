// CTCInventory::OpenQuickAccessMenu() -- opens the owner's quick-access inventory menu unless the in-game menu or the quest start screen is up, the GUI is busy or a hero information screen is showing, and only when the menu is neither active nor closing
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: the empty local std::bitset stand-in is the STLport bitset<274> (36 bytes) of stlport/fable_containers.h, test() declared only under FABLE_RETAIL_STLP_BITSET_TEST_DECL (retail calls 0x00410DE0); bitset pad _pad_0x21[0x23] removed.
// Naming wave 18: the interface-presence stand-in CPresenceBits is std::bitset<274> (STLport 4.6); its test is ?test@?$bitset@$0BBC@@std@@QBE_NI@Z (name-only).
// Naming wave 18: the global stand-in g_pPlayerGui (0x013B8790) is the private static CCountedPointer<CPlayerGui>
//   CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass, read through the inline static accessor Get() (name-only: the bytes are unchanged).
// Retail 0x00583BD5, 255 bytes. Frame-pointer size TU: optimize("y", off) + ("s", on).
// Callees: std::bitset::test 0x00410DE0 + the const CVectorMap::LowerBound 0x004365B0 (two const inline GetInterface
// lookups: the in-game menu component 0xC6 and the quest start component 0xFC) and the non-const LowerBound 0x0040F020
// (the inventory menu component 0xF6), CPlayerGui::GetPHeroInfoScreensManager() const 0x00437CD0 (global 0x013B8790),
// CTCQuickAccessMenu::IsActive() const 0x00625930 / IsQuitting() const 0x00625940 and Activate() 0x00628000 (Ego_r.pdb +
// FableWin.pdb; engine/CTCQuickAccessMenu.h, interface type 0xF6 = TCI_QUICK_ACCESS_MENU).
// Shape: each blocker is `HasTC && component && component->flag (+0xC)` through the const lookup; the type constant
// lives in edi and the lookup key in the one frame word; every blocker returns early.
// Layout: CTCInGameMenu::InGameMenuOpen +0x0C (engine header); the quest start component's flag +0x0C (descriptive);
// CPlayerGui busy byte +0xF6, the hero information screen manager's showing byte +0x34 (descriptive).
#include "fable_compiler.h"
#pragma optimize("y", off)
#pragma optimize("s", on)

#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCQUICKACCESSMENU_ISACTIVE
#define FABLE_RETAIL_CTCQUICKACCESSMENU_ISQUITTING_ACTIVATE
#include "engine/CVectorMap.h"
class CTCBase;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
class CThing { public:
    unsigned char _pad_0x00[0x20];
    std::bitset<274> m_present;                         // +0x20
    CInterfaceMap m_interfaces;                      // +0x44
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** out, long wanted)
    {
        if (m_present.test(wanted)) {
            ETCInterfaceType type = (ETCInterfaceType)(wanted);
            CInterfaceMap* map = &m_interfaces;
            const CInterfaceMap::value_type* it = map->LowerBound(type);
            if (it == map->end() || wanted < it->first)
                it = map->end();
            *out = (T*)((void*)it->second);
            return true;
        }
        return false;
    }
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** out, long wanted) const
    {
        if (m_present.test(wanted)) {
            ETCInterfaceType type = (ETCInterfaceType)(wanted);
            const CInterfaceMap* map = &m_interfaces;
            const CInterfaceMap::value_type* it = map->LowerBound(type);
            if (it == map->end() || wanted < it->first)
                it = map->end();
            *out = (T*)((void*)it->second);
            return true;
        }
        return false;
    }
};
class CTCInGameMenu { public:                               // interface type 0xC6
    unsigned char _pad_0x00[0x0c];
    bool InGameMenuOpen;                             // +0x0c
};
struct CTCQuestStartTarget {                         // interface type 0xFC
    unsigned char _pad_0x00[0x0c];
    bool Active;                                     // +0x0c (descriptive)
};
namespace NHeroInformationScreens {
class CManager { public:
    unsigned char _pad_0x00[0x34];
    bool ScreenShowing;                              // +0x34 (descriptive)
};
}
#include "engine/CCountedPointer.h"
#include "engine/CTCQuickAccessMenu.h"
template <class T> class CTBaseSingletonNoDefaultAlloc {              // the CRTP singleton base of CPlayerGui
    static CCountedPointer<T> PClass;                                // 0x013B8790 ?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A (private static)
public:
    static T& __fastcall Get() { return *PClass; }                   // Ego_r / FableWin ?Get@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@SIAAVCPlayerGui@@XZ (inline)
};
class CPlayerGui { public:
    unsigned char _pad_0x000[0xf6];
    bool GuiBusy;                                    // +0xf6 (descriptive)
    NHeroInformationScreens::CManager* GetPHeroInfoScreensManager() const;   // 0x00437CD0
};

class CTCInventory { public:
    void* __vftable;
    CThing* ParentThing;                             // +0x04
    FABLE_FORCEINLINE const CThing* GetConstParent() const { return ParentThing; }
    void OpenQuickAccessMenu();
};

void CTCInventory::OpenQuickAccessMenu()
{
    CTCInGameMenu* inGameMenu;
    if (GetConstParent()->GetInterface(&inGameMenu, 0xc6) && inGameMenu && inGameMenu->InGameMenuOpen)
        return;
    CTCQuestStartTarget* questStart;
    if (GetConstParent()->GetInterface(&questStart, 0xfc) && questStart && questStart->Active)
        return;
    if (CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get().GuiBusy)
        return;
    if (CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get().GetPHeroInfoScreensManager()->ScreenShowing)
        return;
    CTCQuickAccessMenu* menu;
    if (ParentThing->GetInterface(&menu, 0xf6)) {
        if (!menu->IsActive() && !menu->IsQuitting())
            menu->Activate();
    }
}
// Template instances are compiled with the optimize mode at the end of the source. Their homes in Fable.exe (0x0040F020, 0x004365B0) are /O2 /Oy bodies,
// so the command-line mode is restored here.
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
