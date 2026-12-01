// CTCTavernGameCoinGolf::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo& info) -- DrawPreparePrimitivesForRendering override: base draw-prepare, then FadeOutTableOccupants(false) while the game is being played
// Leaf: ?DrawPreparePrimitivesForRendering@CTCTavernGameCoinGolf@@UAEXABVCEnginePrimitivePrepareInfo@@@Z
// Retail: Fable.exe @ 0x007D4A60, 33 bytes (vtable 0x0126F49C slot 11, `ret 4`; slot 11 of the
//         CTCTavernGame vtable 0x012560BC is DrawPreparePrimitivesForRendering 0x005ECA50).
// Callees: CTCTavernGame::DrawPreparePrimitivesForRendering 0x005ECA50 (non-virtual base call),
//          CTCTavernGameCoinGolf::FadeOutTableOccupants(bool) 0x007D46D0.
// Shape: byte member tested with `mov al ; test al,al` (a bool member, CTCTavernGame::IsBeingPlayed +0x20 at retail offsets).
// Port (WN2B, wfn2 2026-12-01; T3 nf310 0x005ECA50): onto engine/CTCTavernGameCoinGolf.h (FABLE_RETAIL_CTCTAVERNGAME, the class's
//   slot 11 override ?DrawPreparePrimitivesForRendering@CTCTavernGameCoinGolf@@UAEXABVCEnginePrimitivePrepareInfo@@@Z, Ego_r.pdb /
//   FableWin.pdb); the base call binds the PDB virtual ?DrawPreparePrimitivesForRendering@CTCTavernGame@@UAEXABVCEnginePrimitivePrepareInfo@@@Z.
//   Was the made-up ?vfunc_11@CTCTavernGameCoinGolf@@QAEXPAUCRenderContext@@@Z on a local CTCTavernGame over the renamed header class,
//   calling the stand-in ?DrawPreparePrimitivesForRendering@CTCTavernGame@@QAEXPAUCRenderContext@@@Z.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCTAVERNGAME
#include "engine/CTCTavernGameCoinGolf.h"

void CTCTavernGameCoinGolf::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo& info)
{
    CTCTavernGame::DrawPreparePrimitivesForRendering(info);
    if (IsBeingPlayed)
        FadeOutTableOccupants(false);
}
