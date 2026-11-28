#include <math.h>
// Naming (NF480 r2a, 2026-11-28): the global at 0x013961F0 is bound under its PDB data name VIRTUAL_SCREEN_HEIGHT (was g_FableVirtualHeight_013961F0; rename2 reject, T3 rename2).

#include "rebuild_abi.h"
// GFRoundVYToNearestPixel(double y) -- round a virtual-screen coordinate down to the nearest whole render-target pixel
// Leaf: ?GFRoundVYToNearestPixel@@YIMN@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009E1D50. Callees: ?GFGetSystemManager@@YIPAVCSystemManager@@XZ,
//   ?GetRenderTargetDimensions@CDisplayManager@@QAE?BVC2DExtentsI@@XZ 0x009BEDC0 (PDB: returns const C2DExtentsI by value) on
//   CSystemManager::PDisplayManager (+0x60, ESTABLISHED_SPELLINGS 0x013B8390 evidence).
// Naming wave 18: landed as the CDisplayManagerPixelRoundView / CSystemManagerPixelRoundView stand-ins; respelled on the PDB
//   class, member and return spelling (name-only: the bytes are unchanged). The virtual-screen double keeps its row-local
//   spelling (VIRTUAL_SCREEN_* gated).

class C2DExtentsI
{ public:
    fable_i32 X;
    fable_i32 Y;
};

class CDisplayManager
{ public:
    const C2DExtentsI GetRenderTargetDimensions();   // 0x009BEDC0
};

class CSystemManager
{ public:
    fable_u8 unknown000[0x60];
    CDisplayManager* PDisplayManager;                // +0x60
};

extern double VIRTUAL_SCREEN_HEIGHT;

CSystemManager* FABLE_FASTCALL GFGetSystemManager();

float FABLE_FASTCALL GFRoundVYToNearestPixel(double y)
{
    CDisplayManager* displayManager =
        GFGetSystemManager()->PDisplayManager;
    const double onePixel =
        VIRTUAL_SCREEN_HEIGHT /
        displayManager->GetRenderTargetDimensions().Y;
    const fable_i32 pixel =
        static_cast<fable_i32>(floor(y / onePixel));
    return static_cast<float>(pixel * onePixel);
}
