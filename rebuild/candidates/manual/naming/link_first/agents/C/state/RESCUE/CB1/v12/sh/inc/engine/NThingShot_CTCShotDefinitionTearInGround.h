#ifndef FABLE_ENGINE_NTHINGSHOT_CTCSHOTDEFINITIONTEARINGROUND_H
#define FABLE_ENGINE_NTHINGSHOT_CTCSHOTDEFINITIONTEARINGROUND_H
// NThingShot::CTCShotDefinitionTearInGround: class table 0x0123CF9C, base CTCShotDefinitionBase; no members of its own (Ego_r.pdb).
// Virtual functions, access and signatures: the class records of Ego_r.pdb and FableWin.pdb. Needs FABLE_RETAIL_SHOT_DEFINITION_CLASSES (kit C_SHOTTAB_1).
#ifdef FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionBase.h"
namespace NThingShot {
class CTCShotDefinitionTearInGround : public CTCShotDefinitionBase {
public:
    CTCShotDefinitionTearInGround(CThing&);
    static CTCBase* FABLE_FASTCALL Alloc(CThing&);
    static CCharString FABLE_FASTCALL StatGetClassTypeName() { return CCharString("CTCShotDefinitionTearInGround", -1); }
    virtual CCharString GetClassTypeName() const;
protected:
    virtual void InitMovement();                                         // slot 33, 0x007BC8FC
    virtual void UpdateMovement();                                       // slot 35, 0x007BBDCA
    virtual void OnPassingTarget();                                      // slot 41, 0x007BBE24
};
FABLE_STATIC_ASSERT(sizeof(CTCShotDefinitionTearInGround)==0x9c);
}
#endif
#endif
