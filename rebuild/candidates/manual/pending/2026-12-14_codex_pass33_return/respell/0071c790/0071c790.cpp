// Leaf: ?OnInitialActivate@CTCHeroMorph@@UAEXXZ
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCHEROMORPH
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_HERO_MORPH_SERIALISE_PASS29
#define FABLE_RETAIL_HERO_ACTIVATE_PASS33
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_DISPLAYENGINE
#define FABLE_RETAIL_CDISPLAYENGINE_GET3DENGINE
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CTCHeroMorph.h"
#include "engine/CMainGameComponent.h"
#include "engine/CDisplayEngine.h"

void CTCHeroMorph::OnInitialActivate()
{
    Changed = true;
    InitialiseCustomTattoos();
    UploadTextureMorphsToEngine(CMainGameComponent::Get()->GetDisplayEngine().Get3DEngine(), 0, false, 0.0f);
}
