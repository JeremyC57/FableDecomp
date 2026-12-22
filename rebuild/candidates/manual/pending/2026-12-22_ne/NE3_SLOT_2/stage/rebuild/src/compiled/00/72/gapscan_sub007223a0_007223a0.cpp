// CTCHeroMorph::GetMeshTextureMorphs() const -- the pointee of PMeshMorphSet (+0x0C)
// Leaf: ?GetMeshTextureMorphs@CTCHeroMorph@@UBEPAVCMeshMorphSet@CTCAppearanceMorphBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007223A0, thiscall.
// Identity: slot 29 of the class's retail RTTI vftable 0x01265CF4; Ego_r.pdb and FableWin.pdb both list the method, and the class tables of both
//   donors hold it at the matching slot. The body has byte-identical twins elsewhere; the slot separates them.
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE_MESHMORPHSET
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#define FABLE_RETAIL_CLOTHING_MANNEQUIN_DRAW
#define FABLE_RETAIL_CTCHEROMORPH
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_HERO_MORPH_SERIALISE_PASS29
#define FABLE_RETAIL_CTATTOODEF
#define FABLE_RETAIL_CTCHEROMORPH_GETMESHTEXTUREMORPHS
#include "engine/ETCInterfaceType.h"
#include "stlport/fable_map.h"
#include "engine/CTCHeroMorph.h"

CTCAppearanceMorphBase::CMeshMorphSet* CTCHeroMorph::GetMeshTextureMorphs() const
{
    return PMeshMorphSet.Get();
}
