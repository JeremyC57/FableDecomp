// CThingPhysical::SetScale(float) -- keeps the scale and hands it to the graphic appearance, when the thing has one.
// Leaf: ?SetScale@CThingPhysical@@QAEXM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006A4B80. Name: Ego_r.pdb and FableWin.pdb.
// Naming (WN1C wfn1, 2026-12-01): the tail-called 0x004BFA50 binds its Ego_r.pdb / FableWin.pdb spelling
//   ?SetScale@CTCGraphicAppearance@NGraphicAppearance@@QAEXM@Z, declared by engine/NGraphicAppearance_CTCGraphicAppearance.h
//   (FABLE_RETAIL_CTCGRAPHICAPPEARANCE_SCALE, declaration only); the +0x64 word is that component pointer (CThing PTCGraphicAppearance).
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CREATURE_ONCREATE_PASS27
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_SCALE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingPhysical.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"

void CThingPhysical::SetScale(float scale)
{
    Scale = scale;
    if (PTCGraphicAppearance)
        PTCGraphicAppearance->SetScale(scale);
}
