// CSubtitleRenderer::IsInInteractiveState() -- whether the subtitle box is waiting on the player: forced/click flags, a text-complete click-past outside cutscenes, an active casting/fishing-style hero component (0xFC) or a quest-card/gui state
// Retail: Fable.exe (TLC, VC7.1) @ 0x00490A22, 446 bytes, plain `ret`; /Os frame-pointer TU like the landed siblings 0x00490927/0x0048DB46.
// Callees: CSubtitleRenderer::IsTextReadyForClickPast 0x0048E072 (Ego_r.pdb + FableWin.pdb; NF34 respelled the stand-in IsTextFullyShown), IsWaitingForClickPast 0x0048DB46, CPlayerManager::GetMainPlayer 0x00449970,
//   CPlayer::PeekPControlledCreature 0x00487DD0 / GetPControlledCreature 0x00487DC0, IS_THING_ALIVE<CThing*> 0x0043DBF0, bitset::test 0x00410DE0,
//   LowerBound const 0x004365B0 / non-const 0x0040F020, CDisplayEngine::IsRenderingNormalScene 0x00434D60 on CMainGameComponent::Get()+0x28, CPlayerGui::GetPHeroInfoScreensManager 0x00437CD0.
#include "fable_compiler.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
// Leaf: ?IsInInteractiveState@CSubtitleRenderer@@QBE_NXZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Naming wave 18: the interface-presence stand-in CPresenceBits is std::bitset<274> (STLport 4.6); its test is ?test@?$bitset@$0BBC@@std@@QBE_NI@Z (name-only).
// Naming wave 18: the global stand-in g_pPlayerGui (0x013B8790) is the private static CCountedPointer<CPlayerGui>
//   CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass, read through the inline static accessor Get() (name-only: the bytes are unchanged).
// Naming wave 18: the global stand-in g_pMainGameComponent (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// NF171 (2026-11-20, q4768): the hero-info screens manager is NHeroInformationScreens::CManager (engine/NHeroInformationScreens_CManager.h,
//   LAYOUT + ISOPEN: FableWin.pdb ?IsOpen@CManager@NHeroInformationScreens@@QBE_NXZ, inline, the +0x34 byte; the 0x00490927 sibling recipe), so
//   0x00437CD0 binds ?GetPHeroInfoScreensManager@CPlayerGui@@QBEPAVCManager@NHeroInformationScreens@@XZ (Ego_r.pdb + FableWin.pdb; was
//   ..PAUCHeroInfoScreensManager@@, a stand-in struct). The header brings STLport and fable_string.h, so the row's local CWideString, std::pair,
//   std::bitset and CVectorMap specialisation give way to the shared ones (stlport/fable_containers.h, engine/CVectorMap.h with
//   FABLE_RETAIL_STLP_BITSET_TEST_DECL, fable_string.h); the same-TU LowerBound bodies stay, as explicit specialisations (the 0x0064BFBA form).
class CTCBase;
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#include "engine/CVectorMap.h"
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER_LAYOUT
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER_ISOPEN
#include "engine/NHeroInformationScreens_CManager.h"

class C2DVector { public: float X, Y; };
class C2DBoxF { public: float TLX, TLY, BRX, BRY; };
class CRGBColour { public: unsigned char B, G, R, A; };
class CFontBank;
class CGraphicDataBank;

class CFadeInFadeOutBase { public:
    bool       Active;                             // +0x00
    float      FadeInTime;                         // +0x04
    float      FadeOutTime;                        // +0x08
    bool       Closing;                            // +0x0C
    bool       Opening;                            // +0x0D
    float      OpenTimer;                          // +0x10
    float      CloseTimer;                         // +0x14
    CRGBColour ToColour;                           // +0x18
};

struct CRetailVector { void* m_pFirst; void* m_pLast; void* m_pEnd; };   // VC6 vector: 12 bytes

class CSubtitleRenderer {
public:
    void*              __vftable;                  // +0x00
    C2DBoxF            VWindow;                    // +0x04
    C2DBoxF            VTelevisionWindow;          // +0x14
    long               TextCharactersShowing;      // +0x24
    bool               TextGroupHasEntriesRemaining; // +0x28
    long               TextGroupIndex;             // +0x2C
    CWideString        TextGroupTag;               // +0x30
    unsigned char      TextInfoQueue[0x28];        // +0x34 (VC6 deque<CSetTextInfo>)
    CWideString        Text;                       // +0x5C
    CWideString        NameText;                   // +0x60
    CWideString        Button1Text;                // +0x64
    CWideString        Button2Text;                // +0x68
    CWideString        Button3Text;                // +0x6C
    CWideString        Button1OverrideText;        // +0x70
    CWideString        Button2OverrideText;        // +0x74
    unsigned char      Button1Alpha;               // +0x78
    unsigned char      Button2Alpha;               // +0x79
    unsigned long      DisplayFlags;               // +0x7C
    CFontBank*         PFont;                      // +0x80
    CGraphicDataBank*  Graphics;                   // +0x84
    float              MaxDisplayTime;             // +0x88
    float              TextTimer;                  // +0x8C
    long               PlayerModeAdded;            // +0x90
    CRetailVector      PrimitiveHandles;           // +0x94
    CRetailVector      ButtonPrimitiveHandles;     // +0xA0
    CRetailVector      EmbeddedPrimitiveHandles;   // +0xAC
    CRetailVector      EmbeddedGraphics;           // +0xB8
    CRetailVector      EmbeddedHighlights;         // +0xC4
    CRetailVector      EmbeddedHighlightActionNames; // +0xD0
    bool               PausedGame;                 // +0xDC
    bool               AllCharactersDisplayed;     // +0xDD
    bool               InCutscene;                 // +0xDE
    bool               CutsceneSkipped;            // +0xDF
    bool               CutsceneSkippable;          // +0xE0
    bool               CutsceneSkippableWhilePaused; // +0xE1
    bool               CutsceneActionMode;         // +0xE2
    bool               Button1TextOverridden;      // +0xE3
    bool               Button2TextOverridden;      // +0xE4
    bool               DisplayingText;             // +0xE5
    bool               UpdateWhilePaused;          // +0xE6
    bool               UpdateTimer;                // +0xE7
    CFadeInFadeOutBase SkipCutsceneTimer;          // +0xE8
    CFadeInFadeOutBase ButtonPulseTimer;           // +0x104
    bool IsWaitingForClickPast() const;            // 0x0048DB46
    bool IsTextReadyForClickPast() const;          // 0x0048E072
    bool IsInInteractiveState() const;
};


class CTCBase;
// agentNF15: the stand-in CInterfaceMap struct is the explicit specialisation of CVectorMap<ETCInterfaceType, CTCBase*> (the landed
//   0x0074EE90 idiom); 0x0040F020 is its LowerBound (NF14 / established spelling).
enum ETCInterfaceType { };
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
// same-TU stand-in for the interface-map LowerBound (VC7.1 then knows the entry is not derived from the key)
#pragma auto_inline(off)
// inline + noinline: this TU's copy is pick-any (COMDAT selection 2), as the owners 0x0040F020 / 0x004365B0 and every other landed copy emit it (was a strong selection-1 copy).
#pragma optimize("ty", on)   // the /O2 body of 0x0040F020 / 0x004365B0 (60 bytes), not this size-mode TU's
template<> inline __declspec(noinline) CInterfaceMap::const_iterator CInterfaceMap::LowerBound(const ETCInterfaceType& key) const
{
    const_iterator lo = this->begin();
    long count = this->end() - lo;
    while (count > 0) {
        long half = count / 2;
        const_iterator mid = lo + half;
        if (mid->first < key) {
            lo = mid + 1;
            count -= half + 1;
        } else
            count = half;
    }
    return lo;
}
#pragma optimize("", on)
#pragma optimize("y", off)
#pragma optimize("s", on)
#pragma auto_inline(on)
#pragma auto_inline(off)
#pragma optimize("ty", on)   // the /O2 body of 0x0040F020 / 0x004365B0 (60 bytes), not this size-mode TU's
template<> inline __declspec(noinline) CInterfaceMap::iterator CInterfaceMap::LowerBound(const ETCInterfaceType& key)
{
    iterator lo = this->begin();
    long count = this->end() - lo;
    while (count > 0) {
        long half = count / 2;
        iterator mid = lo + half;
        if (mid->first < key) {
            lo = mid + 1;
            count -= half + 1;
        } else
            count = half;
    }
    return lo;
}
#pragma optimize("", on)
#pragma optimize("y", off)
#pragma optimize("s", on)
#pragma auto_inline(on)
class CThing { public:
    unsigned char _pad0[0x20];
    std::bitset<274> m_present;                       // +0x20
    CInterfaceMap m_interfaces;                    // +0x44
    bool HasInterface(long type) const { return m_present.test(type); }
    template <class T> FABLE_FORCEINLINE T* GetInterfaceConst(long type) const
    {
        ETCInterfaceType key = (ETCInterfaceType)type;
        const CInterfaceMap* map = &m_interfaces;
        const CInterfaceMap::value_type* it = map->LowerBound(key);
        return (T*)((it == map->end() || type < it->first) ? map->end() : it)->second;
    }
    template <class T> FABLE_FORCEINLINE T* GetTC(long type)
    {
        ETCInterfaceType key = (ETCInterfaceType)type;
        CInterfaceMap* map = &m_interfaces;
        CInterfaceMap::value_type* it = map->LowerBound(key);
        return (T*)((it == map->end() || type < it->first) ? map->end() : it)->second;
    }
    template <class T> FABLE_FORCEINLINE void GetInterface(long type, T** out)
    {
        ETCInterfaceType key = (ETCInterfaceType)type;
        CInterfaceMap* map = &m_interfaces;
        CInterfaceMap::value_type* it = map->LowerBound(key);
        *out = (T*)((it == map->end() || type < it->first) ? map->end() : it)->second;
    }
};
template <class T> __declspec(noinline) bool __fastcall IS_THING_ALIVE(const T& thing)   // 0x0043DBF0
{
    return thing != 0 && !(reinterpret_cast<const unsigned char*>(thing)[0x91] & 1);   // CThing dead bit +0x91
}
struct CTCA { unsigned char _pad[0xc]; unsigned char m_c; unsigned char m_d; unsigned char _p2[0xe]; unsigned char m_1c; unsigned char _p3[0xa3]; unsigned char m_c0; };
struct CTCB { unsigned char _pad[0xc]; unsigned char m_c; };
class CThingCreatureBase : public CThing { public:};
class CThingPlayerCreature : public CThingCreatureBase { };
class CPlayer { public:
    const CThingPlayerCreature* PeekPControlledCreature() const;   // 0x00487DD0
    CThingPlayerCreature* GetPControlledCreature() const;         // 0x00487DC0
};
// CPlayerManager: the shared model engine/CPlayerManager.h (Ego_r.pdb CPlayerManager; the five accessors declared
//   there with their retail addresses: GetPlayer 0x004498C0 / 0x00449910, GetMainPlayer 0x00449970 / 0x00449960,
//   GetMainPlayerNumber 0x00449700).
#include "engine/CPlayerManager.h"
   // 0x00449970
#define FABLE_RETAIL_CDISPLAYENGINE_RENDERING_NORMAL_PASS26
#include "engine/CDisplayEngine.h"                 // IsRenderingNormalScene 0x00434D60
class CMainGameComponent {
protected:
    static CMainGameComponent* PMainGameComponent;      // 0x013B86A0 ?PMainGameComponent@CMainGameComponent@@1PAV1@A (protected static; ESTABLISHED_SPELLINGS)
public:
    static CMainGameComponent* __fastcall Get() { return PMainGameComponent; }   // Ego_r / FableWin ?Get@CMainGameComponent@@SIPAV1@XZ (inline)
private: public:
    unsigned char _pad0[0x1c];
    CPlayerManager* PPlayerManager;                // +0x1C
    unsigned char _pad1[0x8];
    CDisplayEngine* PDisplayEngine;                // +0x28
};
#include "engine/CCountedPointer.h"
template <class T> class CTBaseSingletonNoDefaultAlloc {              // the CRTP singleton base of CPlayerGui
    static CCountedPointer<T> PClass;                                // 0x013B8790 ?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A (private static)
public:
    static T& __fastcall Get() { return *PClass; }                   // Ego_r / FableWin ?Get@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@SIAAVCPlayerGui@@XZ (inline)
};
class CPlayerGui { public: NHeroInformationScreens::CManager* GetPHeroInfoScreensManager() const; };   // 0x00437CD0

bool CSubtitleRenderer::IsInInteractiveState() const
{
    unsigned long flags = DisplayFlags;
    if (!(flags & 0x4c)) {
        if (InCutscene)
            return false;
        if (DisplayingText) {
            if (!((flags & 0x20) && (flags & 2) && IsTextReadyForClickPast() && AllCharactersDisplayed)) {
                if (!(IsWaitingForClickPast() && IsTextReadyForClickPast() && AllCharactersDisplayed))
                    return false;
            }
        } else {
            const CThingPlayerCreature* hero = CMainGameComponent::Get()->PPlayerManager->GetMainPlayer().PeekPControlledCreature();
            bool busy = false;
            if (IS_THING_ALIVE(hero) && hero->HasInterface(0xfc)) {
                CTCA* c = hero->GetInterfaceConst<CTCA>(0xfc);
                if (c->m_c && !c->m_1c && !c->m_c0)
                    busy = true;
            }
            if (!busy) {
                CTCA* a = 0;
                CThingCreatureBase* h2 = CMainGameComponent::Get()->PPlayerManager->GetMainPlayer().GetPControlledCreature();
                if (h2->HasInterface(0xfc))
                    a = h2->GetTC<CTCA>(0xfc);
                CTCB* b = 0;
                CThingCreatureBase* h3 = CMainGameComponent::Get()->PPlayerManager->GetMainPlayer().GetPControlledCreature();
                if (h3->HasInterface(0xc6))
                    b = h3->GetTC<CTCB>(0xc6);
                return CMainGameComponent::Get()->PDisplayEngine->IsRenderingNormalScene() || (a && a->m_d) || (b && b->m_c)
                    || CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get().GetPHeroInfoScreensManager()->IsOpen();
            }
        }
    }
    return true;
}