// CTCSimpleAppearanceMorph::GetMeshTextureMorphs() const -- the pointee of PMeshMorphSet (+0x0C)
// Leaf: ?GetMeshTextureMorphs@CTCSimpleAppearanceMorph@@UBEPAVCMeshMorphSet@CTCAppearanceMorphBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007275B0, thiscall.
// Identity: slot 29 of the class's retail RTTI vftable 0x012664A4; Ego_r.pdb and FableWin.pdb both list the method, and the class tables of both
//   donors hold it at the matching slot. The body has byte-identical twins elsewhere; the slot separates them.
// Model: the class has no shared header; base and member type are the shared ones. Ego_r.pdb: PMeshMorphSet is
//   CCountedPointer<CTCAppearanceMorphBase::CMeshMorphSet> at +0x0C, 20 bytes in all.
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE_MESHMORPHSET
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#define FABLE_RETAIL_CLOTHING_MANNEQUIN_DRAW
#include "engine/ETCInterfaceType.h"
#include "stlport/fable_map.h"
#include "engine/CTCAppearanceMorphBase.h"
#include "engine/CCountedPointer.h"
class CTCSimpleAppearanceMorph : public CTCAppearanceMorphBase {
public:
    virtual CMeshMorphSet* GetMeshTextureMorphs() const;   // slot 29
private:
    CCountedPointer<CMeshMorphSet> PMeshMorphSet;          // +0x0C
};
FABLE_STATIC_ASSERT(sizeof(CTCSimpleAppearanceMorph) == 0x14);

CTCAppearanceMorphBase::CMeshMorphSet* CTCSimpleAppearanceMorph::GetMeshTextureMorphs() const
{
    return PMeshMorphSet.Get();
}
