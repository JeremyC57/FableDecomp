// CCreatureAction_RemoveFoodFromTable::CCreatureAction_RemoveFoodFromTable(CThingCreatureBase*, CThing*) -- base CCreatureAction_PickUpThingAtTable(owner, thing, "TAKE_FOOD_FROM_TABLE", 0), own vtable (0x0129007C)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00922EE0, length 64 bytes.
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0, CCreatureAction_PickUpThingAtTable::CCreatureAction_PickUpThingAtTable(CThingCreatureBase*, CThing*, const CCharString&, long) @ 0x008440C0, CCharString::~CCharString @ 0x0099EAE0.
// Shape: `ret 8`; the animation name comes from an inline helper returning it by value, so it is built in the one-word frame before any argument is pushed and its address re-derived for the call (a bare temporary argument pushes the trailing constant first and reuses the constructor's eax). Class name from rtti-vtables.tsv (the chunk label is propagated).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "fable_string.h"
#include "engine/CCreatureActionBase.h"
class CCreatureActionBase;
class CThingCreatureBase; class CThing;

class CCreatureAction_PickUpThingAtTable : public CCreatureActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void PerformAction();
    virtual CCreatureActionBase *Clone() const;
 public:   // retail sizeof 0xb4
    unsigned char _body[0xc];
    CCreatureAction_PickUpThingAtTable(CThingCreatureBase* owner, CThing* thing, const CCharString& animation, long kind);   // 0x008440C0
};

static inline CCharString AnimationName() { return CCharString("TAKE_FOOD_FROM_TABLE", -1); }
class CCreatureAction_RemoveFoodFromTable : public CCreatureAction_PickUpThingAtTable {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
 public:   // vtable 0x0129007C
    CCreatureAction_RemoveFoodFromTable(CThingCreatureBase* owner, CThing* thing);
};

CCreatureAction_RemoveFoodFromTable::CCreatureAction_RemoveFoodFromTable(CThingCreatureBase* owner, CThing* thing)
    : CCreatureAction_PickUpThingAtTable(owner, thing, AnimationName(), 0)
{
}