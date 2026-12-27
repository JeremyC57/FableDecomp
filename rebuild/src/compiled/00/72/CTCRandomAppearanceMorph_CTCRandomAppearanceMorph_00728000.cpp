// CTCRandomAppearanceMorph::CTCRandomAppearanceMorph(CThing& thing) -- an empty morph set, a seed taken from the seed of the world, which moves on; registers with
//   the graphic appearance of the thing
// Leaf: ??0CTCRandomAppearanceMorph@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00728000, 188 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CTCBase::CTCBase 0x00686800, CCountedPointer<CMeshMorphSet>::Reset 0x007222F0, CThing::PeekComponent 0x004C7A70, GFROR13 0x00497890,
//   CTCGraphicAppearance::RegisterComponent 0x004BD390.
// Class tables: 0x0126653C and 0x01266520; CTCAppearanceMorphBase 0x01265B34, CAGraphicAppearanceComponent 0x0125A170.
#define FABLE_RETAIL_CAGRAPHICAPPEARANCECOMPONENT_INLINE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_REGISTERCOMPONENT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_VT_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE_CONSTRUCT
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE_MESHMORPHSET
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CMAINGAMECOMPONENT_SAMPLEBANK_WORLDSEED
#define FABLE_RETAIL_VT_CTCRANDOMAPPEARANCEMORPH
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_DECL_ONLY
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CArray.h"
#include "engine/CThing.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/CMainGameComponent.h"
#include "engine/GFRandom.h"
#include "engine/CTCRandomAppearanceMorph.h"

CTCRandomAppearanceMorph::CTCRandomAppearanceMorph(CThing& thing)
    : CTCAppearanceMorphBase(thing), PTCSkeletalMorph(0)
{
    PMeshMorphSet.Reset(new CMeshMorphSet);
    Seed = *thing.PeekComponent().GetWorldSeed();
    unsigned long* seed = thing.PeekComponent().GetWorldSeed();
    *seed = *seed * 0x24a1 + 0x24df;
    *seed = GFROR13(*seed);
    ParentThing->GetTCGraphicAppearance()->RegisterComponent(*this);
}
