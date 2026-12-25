#ifndef FABLE_ENGINE_CTCGRAPHICAPPEARANCESTATICMESHFADEOUTONPROXIMITY_H
#define FABLE_ENGINE_CTCGRAPHICAPPEARANCESTATICMESHFADEOUTONPROXIMITY_H
#ifdef FABLE_RETAIL_CTCSMFADE_PASS22
#include "engine/CTCBase.h"
#include "engine/NGraphicAppearance_CAGraphicAppearanceComponent.h"
#ifdef FABLE_RETAIL_VT_NGRAPHICAPPEARANCE_CTCGRAPHICAPPEARANCESTATICMESHFADEOUTONPROXIMITY
#include "stlport/fable_containers.h"
class CCharString; enum ETCInterfaceType;
namespace NGraphicAppearance { class CGraphicAppearanceDrawInfo; class CMeshInfo; class CTCGraphicAppearance; }
#endif
namespace NGraphicAppearance {
class CTCGraphicAppearance;class CGraphicAppearanceDrawInfo;class CPrimitive;
class CTCGraphicAppearanceStaticMeshFadeOutOnProximity:public CTCBase,public CAGraphicAppearanceComponent {
#ifdef FABLE_RETAIL_VT_NGRAPHICAPPEARANCE_CTCGRAPHICAPPEARANCESTATICMESHFADEOUTONPROXIMITY
// Off by default. Every virtual function of the class, in the order of the FableWin.pdb class record. Declarations only.
public:
    CTCGraphicAppearanceStaticMeshFadeOutOnProximity(CThing &);
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCGraphicAppearanceStaticMeshFadeOutOnProximity();
    virtual void OnAppearanceClear();
    virtual bool OnAppearanceDraw(NGraphicAppearance::CTCGraphicAppearance &, const NGraphicAppearance::CGraphicAppearanceDrawInfo &);
    virtual void GetMeshesUsed(std::vector<NGraphicAppearance::CMeshInfo,std::allocator<NGraphicAppearance::CMeshInfo> > &) const;
#endif
public:
    CPrimitive* PrimHandle;
#ifndef FABLE_RETAIL_VT_NGRAPHICAPPEARANCE_CTCGRAPHICAPPEARANCESTATICMESHFADEOUTONPROXIMITY
    virtual bool OnAppearanceDraw(CTCGraphicAppearance&,const CGraphicAppearanceDrawInfo&);
#endif
#ifdef FABLE_RETAIL_CTCSMFADE_ONAPPEARANCECLEAR
    // LF5 opt-in (link-first, row 0x0077BE30): Ego_r.pdb 0x00785750 + FableWin.pdb 0x0263C5D0 ?OnAppearanceClear@CTCGraphicAppearanceStaticMeshFadeOutOnProximity@NGraphicAppearance@@UAEXXZ, the
    // CAGraphicAppearanceComponent slot override (`mov dword ptr [ecx+4],0 ; ret`: PrimHandle +0x10 from the component base +0x0C). Declaration only:
    // an override of the base slot, no new slot, no layout change.
#ifndef FABLE_RETAIL_VT_NGRAPHICAPPEARANCE_CTCGRAPHICAPPEARANCESTATICMESHFADEOUTONPROXIMITY
    virtual void OnAppearanceClear();
#endif
#endif
};
}
FABLE_STATIC_ASSERT_AT(20, sizeof(NGraphicAppearance::CTCGraphicAppearanceStaticMeshFadeOutOnProximity)==20);
#endif
#endif
// Retail opt-in (Codex pass22): Original Ego_r/FableWin size20,CTCBase@0,component@12,PrimHandle@16; native0077BEC0 secondary draw.
