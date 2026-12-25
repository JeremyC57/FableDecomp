#ifndef FABLE_ENGINE_NGRAPHICAPPEARANCE_CTCGRAPHICAPPEARANCEANIMATEDMESH_H
#define FABLE_ENGINE_NGRAPHICAPPEARANCE_CTCGRAPHICAPPEARANCEANIMATEDMESH_H
// NGraphicAppearance::CTCGraphicAppearanceAnimatedMesh (agentC37, row 0x0077B350): the appearance component that draws a thing's main
// graphic as one animated mesh. Ego_r.pdb layout (struct_layouts_egor.tsv): 20 bytes, CTCBase + CAGraphicAppearanceComponent (+0x0C) +
// CPrimitive* PrimHandle +0x10. Virtuals named by Ego_r: OnAppearanceDraw (0x0077B350), OnAppearanceClear.
// Needs FABLE_RETAIL_CTCBASE.
#include "rebuild_abi.h"
#include "engine/CTCBase.h"
#include "engine/NGraphicAppearance_CAGraphicAppearanceComponent.h"
#ifdef FABLE_RETAIL_VT_NGRAPHICAPPEARANCE_CTCGRAPHICAPPEARANCEANIMATEDMESH
#include "stlport/fable_containers.h"
class CCharString; enum ETCInterfaceType;
namespace NGraphicAppearance { class CGraphicAppearanceDrawInfo; class CMeshInfo; class CTCGraphicAppearance; }
#endif
namespace NGraphicAppearance {
class CPrimitive;
class CTCGraphicAppearance;
class CGraphicAppearanceDrawInfo;
class CTCGraphicAppearanceAnimatedMesh : public CTCBase, public CAGraphicAppearanceComponent {
#ifdef FABLE_RETAIL_VT_NGRAPHICAPPEARANCE_CTCGRAPHICAPPEARANCEANIMATEDMESH
// Off by default. Every virtual function of the class, in the order of the FableWin.pdb class record. Declarations only.
public:
    CTCGraphicAppearanceAnimatedMesh(CThing &);
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCGraphicAppearanceAnimatedMesh();
    virtual void FrameUpdate();
    virtual bool HasFrameUpdate() const;
    virtual void OnCreate();
    virtual void OnAppearanceClear();
    virtual bool OnAppearanceDraw(NGraphicAppearance::CTCGraphicAppearance &, const NGraphicAppearance::CGraphicAppearanceDrawInfo &);
    virtual void GetMeshesUsed(std::vector<NGraphicAppearance::CMeshInfo,std::allocator<NGraphicAppearance::CMeshInfo> > &) const;
#endif
public:
#ifndef FABLE_RETAIL_VT_NGRAPHICAPPEARANCE_CTCGRAPHICAPPEARANCEANIMATEDMESH
    virtual bool OnAppearanceDraw(CTCGraphicAppearance& tc_appearance, const CGraphicAppearanceDrawInfo& draw_info);   // 0x0077B350
#endif
#ifndef FABLE_RETAIL_VT_NGRAPHICAPPEARANCE_CTCGRAPHICAPPEARANCEANIMATEDMESH
    virtual void OnAppearanceClear();
#endif
#ifdef FABLE_RETAIL_CLOTHING_MANNEQUIN_DRAW
    static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType() { return TCI_GRAPHIC_APPEARANCE_BASIC_COMPONENT; }
#endif
    CPrimitive* PrimHandle;                                 // +0x10
};
}
FABLE_STATIC_ASSERT_AT(21, sizeof(NGraphicAppearance::CTCGraphicAppearanceAnimatedMesh) == 0x14);
#endif // FABLE_ENGINE_NGRAPHICAPPEARANCE_CTCGRAPHICAPPEARANCEANIMATEDMESH_H
