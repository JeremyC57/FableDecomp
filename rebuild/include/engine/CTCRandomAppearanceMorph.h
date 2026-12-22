#ifndef FABLE_ENGINE_CTCRANDOMAPPEARANCEMORPH_H
#define FABLE_ENGINE_CTCRANDOMAPPEARANCEMORPH_H
#include "engine/CTCAppearanceMorphBase.h"
#include "engine/NGraphicAppearance_CAGraphicAppearanceComponent.h"
#include "engine/CCountedPointer.h"
namespace NGraphicAppearance {class CPrimitive;}
class CTCSkeletalMorph;
// Both original complete records; retail arrays shrink16->12 and native fields10/18/1c/28.
class CTCRandomAppearanceMorph : public CTCAppearanceMorphBase, public NGraphicAppearance::CAGraphicAppearanceComponent {
#ifdef FABLE_RETAIL_DECAPITATE_PASS29
public:
 static CCharString FABLE_FASTCALL StatGetClassTypeName(){return CCharString("CTCRandomAppearanceMorph");}
 void UpdateDecapitationStatus();
#endif
#ifdef FABLE_RETAIL_CTCRANDOMAPPEARANCEMORPH_GETMESHTEXTUREMORPHS
public:
 // Opt-in (row 0x007284F0): ?GetMeshTextureMorphs@CTCRandomAppearanceMorph@@UBEPAVCMeshMorphSet@CTCAppearanceMorphBase@@XZ, the slot-29
 // override (vftable 0x0126653C). Both PDBs list it; declaration only, no layout change.
 virtual CMeshMorphSet* GetMeshTextureMorphs() const;
#endif
private:
 void UpdateMorphSet();
 CCountedPointer<CTCAppearanceMorphBase::CMeshMorphSet> PMeshMorphSet;
 unsigned long Seed;
 std::vector<NGraphicAppearance::CPrimitive*> PrimHandles;
 CTCSkeletalMorph* PTCSkeletalMorph;
#ifdef FABLE_RETAIL_CTCRANDOMAPPEARANCEMORPH_SELFROWS_HP_G1PP2_2
    // autoport opt-in (add-only, off by default): retail declarations this header lacks (Ego_r.pdb / FableWin.pdb spellings).
    // row 0x007283F0: ?UpdateDecapitationStatus@CTCRandomAppearanceMorph@@QAEXXZ
public:
    void UpdateDecapitationStatus();
#endif
};
FABLE_STATIC_ASSERT_AT(17, sizeof(CTCRandomAppearanceMorph)==0x2c);
#endif
