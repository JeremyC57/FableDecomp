#ifndef FABLE_ENGINE_CTCGRAPHICAPPEARANCESTATICMESHFADEOUTONPROXIMITY_H
#define FABLE_ENGINE_CTCGRAPHICAPPEARANCESTATICMESHFADEOUTONPROXIMITY_H
#ifdef FABLE_RETAIL_CTCSMFADE_PASS22
#include "engine/CTCBase.h"
#include "engine/NGraphicAppearance_CAGraphicAppearanceComponent.h"
namespace NGraphicAppearance {
class CTCGraphicAppearance;class CGraphicAppearanceDrawInfo;class CPrimitive;
class CTCGraphicAppearanceStaticMeshFadeOutOnProximity:public CTCBase,public CAGraphicAppearanceComponent {
public:
    CPrimitive* PrimHandle;
    virtual bool OnAppearanceDraw(CTCGraphicAppearance&,const CGraphicAppearanceDrawInfo&);
#ifdef FABLE_RETAIL_CTCSMFADE_ONAPPEARANCECLEAR
    // LF5 opt-in (link-first, row 0x0077BE30): Ego_r.pdb 0x00785750 + FableWin.pdb 0x0263C5D0 ?OnAppearanceClear@CTCGraphicAppearanceStaticMeshFadeOutOnProximity@NGraphicAppearance@@UAEXXZ, the
    // CAGraphicAppearanceComponent slot override (`mov dword ptr [ecx+4],0 ; ret`: PrimHandle +0x10 from the component base +0x0C). Declaration only:
    // an override of the base slot, no new slot, no layout change.
    virtual void OnAppearanceClear();
#endif
};
}
FABLE_STATIC_ASSERT(sizeof(NGraphicAppearance::CTCGraphicAppearanceStaticMeshFadeOutOnProximity)==20);
#endif
#endif
// Retail opt-in (Codex pass22): Original Ego_r/FableWin size20,CTCBase@0,component@12,PrimHandle@16; native0077BEC0 secondary draw.
