// Leaf: ?CThingPhysical_SetScale@@YIXPAVCThingPhysical@@HM@Z
// Naming (WN1C wfn1, 2026-12-01): the tail-called 0x004BFA50 binds its Ego_r.pdb / FableWin.pdb spelling
//   ?SetScale@CTCGraphicAppearance@NGraphicAppearance@@QAEXM@Z, declared by engine/NGraphicAppearance_CTCGraphicAppearance.h
//   (FABLE_RETAIL_CTCGRAPHICAPPEARANCE_SCALE, declaration only); the +0x64 word is that component pointer (CThing PTCGraphicAppearance).
//   Was the stand-in ?sub_4bfa50@@YIXPAUSub64@@HM@Z (a __fastcall with an unused edx: the same `ecx = component, float on the stack`
//   tail call). The self keeps its landed spelling (not this row's naming item).
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_SCALE
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"

class CThingPhysical { public:
    char pad[0x64];
    NGraphicAppearance::CTCGraphicAppearance* f64;      // +0x64
    char pad2[0x9c - 0x64 - 4];
    float f9c;       // +0x9c
};

void __fastcall CThingPhysical_SetScale(CThingPhysical* physical, int edx, float scale)
{
    physical->f9c = scale;
    if (physical->f64)
        physical->f64->SetScale(scale);
}
