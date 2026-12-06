#ifndef FABLE_ENGINE_CCREATUREACTION_THROWGAMEOBJECT_H
#define FABLE_ENGINE_CCREATUREACTION_THROWGAMEOBJECT_H
// CCreatureAction_ThrowGameObject (new header, agent BEH5, 2026-12-06; HEADER_REQUESTS of DEF / DEF2 for the CWorld::EA* rows). Ego_r.pdb LF_CLASS CCreatureAction_ThrowGameObject:
//   public CCreatureActionBase; ctor, the overrides and the private members as listed there (attrs public / public virtual / private);
//   destructor, copy ctor and operator= compiler-generated (Ego_r attrs `compiler-generated`), so none is declared here.
// Retail: vftable 0x01259044 (RTTI CCreatureAction_ThrowGameObject), slot 0 the deleting dtor 0x0062D920; sizeof 0xB4 = Clone's `push 0B4h` (Ego_r 0xC0: its
//   CCreatureActionBase is 0xB4 against retail's 0xA8, the STLport containers). Needs the retail CCreatureActionBase model
//   (FABLE_RETAIL_CCREATUREACTIONBASE) and engine/CCreatureActionBase.h first.
#ifdef FABLE_RETAIL_CCREATUREACTIONBASE
#include "rebuild_abi.h"
#include "engine/CCreatureActionBase.h"
class CThingCreatureBase;
#include "engine/C3DVector.h"
class CCreatureAction_ThrowGameObject : public CCreatureActionBase {
public:
    CCreatureAction_ThrowGameObject(CThingCreatureBase& creature, const C3DVector& force);   // 0x0062D890 ??0CCreatureAction_ThrowGameObject@@QAE@AAVCThingCreatureBase@@ABVC3DVector@@@Z (Ego_r + FableWin)
    virtual void PerformAction();                                               // 0x00846090 slot 3 ?PerformAction@CCreatureAction_ThrowGameObject@@UAEXXZ (Ego_r + FableWin)
    virtual CCreatureActionBase* Clone() const;                                 // 0x0062F290 slot 11 ?Clone@CCreatureAction_ThrowGameObject@@UBEPAVCCreatureActionBase@@XZ (Ego_r + FableWin; new 0xB4)
private:
    C3DVector Force;                                                            // +0xA8 (Ego_r +180 over its 0xB4 base)
};
FABLE_STATIC_ASSERT_AT(22, sizeof(CCreatureAction_ThrowGameObject) == 0xb4);
#endif // FABLE_RETAIL_CCREATUREACTIONBASE
#endif // FABLE_ENGINE_CCREATUREACTION_THROWGAMEOBJECT_H
