#ifndef FABLE_ENGINE_CTCCAMERAPOINTBUILDING_H
#define FABLE_ENGINE_CTCCAMERAPOINTBUILDING_H
// CTCCameraPointBuilding : CTCCameraPointDefinitionBase (Ego_r.pdb struct_layouts_egor.tsv, 68 bytes: InMyBuilding +0x40, ExitPoint +0x41,
// StartPoint +0x42). Members by Ego_r.pdb / FableWin.pdb name: ?IsLeafCriteriaMet@CTCCameraPointBuilding@@UAE_NXZ (slot 29, 0x0075DAA0) and
// ?GetOwnerBuilding@CTCCameraPointBuilding@@ABE_NPAPBVCThingBuilding@@@Z (private, 0x0075D940). Declarations only; only what rows use.
// Needs FABLE_RETAIL_CTCBASE and FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_VTABLE.
#include "engine/CTCCameraPointGeneralCase.h"
class CThingBuilding;
class CTCCameraPointBuilding : public CTCCameraPointDefinitionBase {
public:
    virtual ECameraPointType GetCameraPointType() const;                 // slot 28
    virtual bool IsLeafCriteriaMet();                                    // slot 29 0x0075DAA0
private:
    bool GetOwnerBuilding(const CThingBuilding** building) const;        // 0x0075D940
    bool InMyBuilding;                                                   // +0x40
    bool ExitPoint;                                                      // +0x41
    bool StartPoint;                                                     // +0x42
};
FABLE_STATIC_ASSERT(sizeof(CTCCameraPointBuilding) == 0x44);
#endif
