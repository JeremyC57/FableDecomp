// CTCRandomAppearanceMorph::GetMeshTextureMorphs() const -- the pointee of PMeshMorphSet (+0x10)
// Leaf: ?GetMeshTextureMorphs@CTCRandomAppearanceMorph@@UBEPAVCMeshMorphSet@CTCAppearanceMorphBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007284F0, thiscall.
// Identity: slot 29 of the class's retail RTTI vftable 0x0126653C; Ego_r.pdb and FableWin.pdb both list the method, and the class tables of both
//   donors hold it at the matching slot. The body has byte-identical twins elsewhere; the slot separates them.
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE_MESHMORPHSET
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#define FABLE_RETAIL_CLOTHING_MANNEQUIN_DRAW
#define FABLE_RETAIL_CTCRANDOMAPPEARANCEMORPH_GETMESHTEXTUREMORPHS
#include "engine/ETCInterfaceType.h"
#include "stlport/fable_map.h"
#include "engine/CTCRandomAppearanceMorph.h"

CTCAppearanceMorphBase::CMeshMorphSet* CTCRandomAppearanceMorph::GetMeshTextureMorphs() const
{
    return PMeshMorphSet.Get();
}
