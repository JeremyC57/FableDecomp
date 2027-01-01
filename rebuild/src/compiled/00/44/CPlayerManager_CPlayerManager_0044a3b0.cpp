// CPlayerManager::CPlayerManager(CMainGameComponent&, const CGameDefinitionManager&) -- the non-copyable base, the component and definition-manager pointers, an empty player list, then the four hero-swap player script names ("hero_swap_1.tng" .. "hero_swap_4.tng")
// Leaf: ??0CPlayerManager@@QAE@AAVCMainGameComponent@@ABVCGameDefinitionManager@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0044A3B0, 382 bytes (padded to 384), `ret 8`, returns `this`; one caller
//   CMainGameComponent::InitPlayerManager 0x0041732A (landed: `new CPlayerManager(*this, CGameDefinitionManager::Get())`).
// Label: the catalog name HeroSwapState::Initialize is wrong: the vptr stored is 0x01231CD0 (.?AVCPlayerManager@@, slot 0 =
//   the deleting destructor 0x0044C030) and Ego_r.pdb has ??0CPlayerManager@@QAE@AAVCMainGameComponent@@ABVCGameDefinitionManager@@@Z;
//   the HeroSwap name comes from the member HeroSwapPlayerScriptNames.
// Callees: CBaseClassNonCopyable::CBaseClassNonCopyable @ 0x0099A2F0, CCharString(const char*, long) @ 0x0099EBF0,
//   CCharString(const CCharString&) @ 0x0099EC30, vector<CCharString>::_M_insert_overflow @ 0x00433530, ~CCharString @ 0x0099EAE0.
// Layout: as the landed ~CPlayerManager 0x0044A140 (engine/CPlayerManager.h carries the 16-byte-vector PDB offsets, so the class
//   is modelled locally): Component +4, DefinitionManager +8, Players +0xc, PlayerNeutral +0x18, MainPlayer +0x1c (neither is
//   set here), HeroSwapPlayerScriptNames +0x20 (12-byte STLport vectors).
// Shape: STLport push_back inline (placement copy with its null test, `_M_finish += 1` through the CSE'd element size in ebp);
//   each name is a named local in its own scope; the overflow 0x00433530 (shared header) is visible and never touches the
//   __false_type tag, so VC homes the tag on the name's own slot as retail does.
#define FABLE_RETAIL_CCHARSTRING
// Inline-budget: FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE (shared header) -- 0x00433530 has __uninitialized_copy expanded (0x00433581..0x004335A4); without it the copy of 0x00433530 differs
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE   // vector<CCharString>::_M_insert_overflow 0x00433530 has it expanded
#include "fable_string.h"
#include "stlport/fable_containers.h"

class CBaseClassNonCopyable {
protected:                                         // ctor and virtual dtor are protected (IAE / MAE)
    CBaseClassNonCopyable();                             // 0x0099A2F0
    virtual ~CBaseClassNonCopyable();                    // 0x0099A300
};
class CMainGameComponent;
class CGameDefinitionManager;
class CPlayer;
class CPlayerManager : public CBaseClassNonCopyable {
public:
    CMainGameComponent*           Component;             // +0x04
    const CGameDefinitionManager* DefinitionManager;     // +0x08
    std::vector<CPlayer*>        Players;               // +0x0c
    long                          PlayerNeutral;         // +0x18
    long                          MainPlayer;            // +0x1c
    std::vector<CCharString>     HeroSwapPlayerScriptNames;   // +0x20
    CPlayerManager(CMainGameComponent& component, const CGameDefinitionManager& defs);
    virtual ~CPlayerManager();                           // 0x0044A140
};

CPlayerManager::CPlayerManager(CMainGameComponent& component, const CGameDefinitionManager& defs)
    : Component(&component), DefinitionManager(&defs)
{
    {
        CCharString name("hero_swap_1.tng");
        HeroSwapPlayerScriptNames.push_back(name);
    }
    {
        CCharString name("hero_swap_2.tng");
        HeroSwapPlayerScriptNames.push_back(name);
    }
    {
        CCharString name("hero_swap_3.tng");
        HeroSwapPlayerScriptNames.push_back(name);
    }
    {
        CCharString name("hero_swap_4.tng");
        HeroSwapPlayerScriptNames.push_back(name);
    }
}