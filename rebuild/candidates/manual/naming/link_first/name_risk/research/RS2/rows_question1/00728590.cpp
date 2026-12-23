// __fastcall this=ecx, flags=stack. base /O2 /Oy (no pragma). family len30 x22 (template 00412b00)
// Leaf: ??_GCTCRandomAppearanceMorph@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ?ScalarDeletingDestructor@CTCRandomAppearanceMorph@@QAEPAXI@Z).
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#define FABLE_RETAIL_CAGRAPHICAPPEARANCECOMPONENT
#include "engine/ETCInterfaceType.h"
#include "stlport/fable_map.h"
#include "engine/CTCAppearanceMorphBase.h"
#include "engine/NGraphicAppearance_CAGraphicAppearanceComponent.h"
#include "stlport/fable_containers.h"
class CCharString; class CPersistContext; class CTCBase;
namespace NGraphicAppearance { class CGraphicAppearanceDrawInfo; class CMeshInfo; class CTCGraphicAppearance; }
class CTCRandomAppearanceMorph : public CTCAppearanceMorphBase, public NGraphicAppearance::CAGraphicAppearanceComponent {
public:
    CTCRandomAppearanceMorph(CThing & a0) : CTCAppearanceMorphBase(a0) { }          // scaffolding for the table
private:
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCRandomAppearanceMorph();
    virtual CTCAppearanceMorphBase::CMeshMorphSet *GetMeshTextureMorphs() const;
    virtual void OnSerialise(CPersistContext &, bool);
    virtual bool IsComponentSerialisable() const;
    virtual void OnCreate();
    virtual void Copy(const CTCBase &);
    virtual void OnAppearanceClear();
    virtual bool OnAppearanceDraw(NGraphicAppearance::CTCGraphicAppearance &, const NGraphicAppearance::CGraphicAppearanceDrawInfo &);
    virtual void GetMeshesUsed(std::vector<NGraphicAppearance::CMeshInfo,std::allocator<NGraphicAppearance::CMeshInfo> > &) const;
private:
};

 CTCRandomAppearanceMorph* Make_00728590(CThing & a0) { return new CTCRandomAppearanceMorph(a0); }          // scaffolding: writes the table and with it this function
