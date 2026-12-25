#ifndef FABLE_ENGINE_NGRAPHICAPPEARANCE_CTCGRAPHICAPPEARANCESTATICMESH_H
#define FABLE_ENGINE_NGRAPHICAPPEARANCE_CTCGRAPHICAPPEARANCESTATICMESH_H
#include "engine/CTCBase.h"
#include "engine/NGraphicAppearance_CAGraphicAppearanceComponent.h"
#ifdef FABLE_RETAIL_VT_NGRAPHICAPPEARANCE_CTCGRAPHICAPPEARANCESTATICMESH
#include "stlport/fable_containers.h"
class CCharString; enum ETCInterfaceType;
namespace NGraphicAppearance { class CGraphicAppearanceDrawInfo; class CMeshInfo; class CTCGraphicAppearance; }
#endif
namespace NGraphicAppearance {
class CPrimitive;
// Original complete member set, both PDBs, size20; secondary component@12.
class CTCGraphicAppearanceStaticMesh:public CTCBase,public CAGraphicAppearanceComponent {
#ifdef FABLE_RETAIL_VT_NGRAPHICAPPEARANCE_CTCGRAPHICAPPEARANCESTATICMESH
// Off by default. Every virtual function of the class, in the order of the FableWin.pdb class record. Declarations only.
public:
    CTCGraphicAppearanceStaticMesh(CThing &);
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCGraphicAppearanceStaticMesh();
    virtual void OnInitialActivate();
    virtual void OnAppearanceClear();
    virtual bool OnAppearanceDraw(NGraphicAppearance::CTCGraphicAppearance &, const NGraphicAppearance::CGraphicAppearanceDrawInfo &);
    virtual void GetMeshesUsed(std::vector<NGraphicAppearance::CMeshInfo,std::allocator<NGraphicAppearance::CMeshInfo> > &) const;
#endif
public:
#ifndef FABLE_RETAIL_VT_NGRAPHICAPPEARANCE_CTCGRAPHICAPPEARANCESTATICMESH
 virtual bool OnAppearanceDraw(CTCGraphicAppearance&,const CGraphicAppearanceDrawInfo&);
#endif
#ifndef FABLE_RETAIL_VT_NGRAPHICAPPEARANCE_CTCGRAPHICAPPEARANCESTATICMESH
 virtual void OnAppearanceClear();
#endif
#ifndef FABLE_RETAIL_VT_NGRAPHICAPPEARANCE_CTCGRAPHICAPPEARANCESTATICMESH
 virtual void GetMeshesUsed(std::vector<CMeshInfo>&)const;
#endif
private:
 CPrimitive* PrimHandle;
};
}
FABLE_STATIC_ASSERT_AT(17, sizeof(NGraphicAppearance::CTCGraphicAppearanceStaticMesh)==20);
#endif
