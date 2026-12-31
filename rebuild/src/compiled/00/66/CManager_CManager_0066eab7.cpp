// NHeroInformationScreens::CManager::CManager(CWorld* world) -- hero information screen manager: 11 empty screen slots, reset scroll bar
// Leaf: ??0CManager@NHeroInformationScreens@@QAE@AAVCWorld@@@Z
// NF539 (2026-11-30; item 4, NF533-1 screen): the self ??0CManager@NHeroInformationScreens@@QAE@PAVCWorld@@@Z respelled to the PDB spelling ??0CManager@NHeroInformationScreens@@QAE@AAVCWorld@@@Z (the one the
//   table binds here; no engine header declares this CManager ctor). R489-3: the parameter is never null-tested, reassigned or indexed; the same pushed address.
// Retail: Fable.exe @ 0x0066EAB7, 90 bytes, __thiscall `ret 4`, frame-pointer size TU (`push ebp ; mov ebp,esp`).
// Screens is built with STLport's vector(size_type n, const T& val, const allocator&) (0x0066ECBE) for 11 null
// entries: the null value temporary is homed in the dead `world` slot ([ebp+8], after World is stored) and the
// allocator temporary in its high byte ([ebp+0Bh]). InventoryScreens / ScrollBarIndices are default-constructed
// inline (zero stores), then CurrentScreen, LastScreen, HighlightedScreen = 0 and OpenFlag = false, the
// ScreenEffectFade member ctor (0x00436560; manifest label CTCHeroStats::SoberUp is propagated) and finally
// InitialiseScrollBarIndices(5) (0x0066EA85, landed). Caller 0x0043BA7C.
// Layout: retail NHeroInformationScreens::CManager with 12-byte STLport vectors, as the landed 0x0066EA85 / 0x0066E941
// (Ego_r.pdb names; its 16-byte vectors put every member after Screens 4..12 bytes higher). engine/CManager.h is the
// unrelated NUISystem manager.
#define FABLE_RETAIL_STLP_VECTOR_FILL_NOINLINE        // the fill constructor 0x0066ECBE, visible and out of line
#define FABLE_RETAIL_STLP_FILL_N_FASTCALL
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27   // allocate expanded in 0x0066EC8A
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_CFADEINFADEOUTBASE_HP26_CTOR
#define FABLE_RETAIL_CFADEINFADEOUTBASE_NATURAL_PADDING
#include "engine/CFadeInFadeOutBase.h"               // the constructor 0x00436560
namespace NHeroInformationScreens { class CBase; }
class CWorld;
#pragma optimize("s", on)
#pragma optimize("y", off)
namespace NHeroInformationScreens {
class CBase;
class CManager {
public:
    CManager(CWorld& world);
    void InitialiseScrollBarIndices(long count);         // 0x0066EA85
    CWorld*               World;                         // +0x00
    std::vector<const CBase*> Screens;                       // +0x04
    std::vector<const CBase*> InventoryScreens;              // +0x10
    std::vector<long>         ScrollBarIndices;              // +0x1c
    long                  CurrentScreen;                 // +0x28
    long                  LastScreen;                    // +0x2c
    long                  HighlightedScreen;             // +0x30
    bool                  OpenFlag;                      // +0x34
    CFadeInFadeOutBase    ScreenEffectFade;              // +0x38
};
enum { NUM_HERO_INFORMATION_SCREENS = 11 };
CManager::CManager(CWorld& world)
    : World(&world),
      Screens(NUM_HERO_INFORMATION_SCREENS, 0),
      CurrentScreen(0),
      LastScreen(0),
      HighlightedScreen(0),
      OpenFlag(false)
{
    InitialiseScrollBarIndices(5);
}
}
#pragma optimize("y", on)   // the state at the end of the unit is the one VC7.1 compiles the template instances with. Fidelity: scaffolding, not retail (R-NF409-2: only template instances change, not the function)
