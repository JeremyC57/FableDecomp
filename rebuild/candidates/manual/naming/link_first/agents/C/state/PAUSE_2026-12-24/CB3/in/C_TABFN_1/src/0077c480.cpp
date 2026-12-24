// NGraphicAppearance::CTCGraphicAppearanceSprite::OnCreate() -- does nothing
// Leaf: ?OnCreate@CTCGraphicAppearanceSprite@NGraphicAppearance@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0077C480, 1 bytes, thiscall; slot 4 of the class table 0x0126AE94.
// Name: Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CAGRAPHICAPPEARANCECOMPONENT
#include "engine/CTCBase.h"
#include "engine/NGraphicAppearance_CAGraphicAppearanceComponent.h"
#include "stlport/fable_containers.h"
class CCharString; enum ETCInterfaceType;
namespace NGraphicAppearance { class CGraphicAppearanceDrawInfo; class CMeshInfo; class CTCGraphicAppearance; }
namespace NGraphicAppearance {
class CTCGraphicAppearanceSprite : public CTCBase, public NGraphicAppearance::CAGraphicAppearanceComponent {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CTCGraphicAppearanceSprite();
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void FrameUpdate();
    virtual bool HasFrameUpdate() const;
    virtual void OnCreate();
    virtual void OnAppearanceClear();
    virtual bool OnAppearanceDraw(NGraphicAppearance::CTCGraphicAppearance &, const NGraphicAppearance::CGraphicAppearanceDrawInfo &);
    virtual void GetMeshesUsed(std::vector<NGraphicAppearance::CMeshInfo,std::allocator<NGraphicAppearance::CMeshInfo> > &) const;
    virtual bool IsAppearanceSentEveryRenderFrame();
  };

void CTCGraphicAppearanceSprite::OnCreate()
{
}

}
