// CTCActionUseBuyHouse::OnCreate  @ retail 0x0072e7f0
// Leaf: ?OnCreate@CTCActionUseBuyHouse@@UAEXXZ
// Layout inferred from disasm:
//   push esi ; mov esi,ecx            -> save this
//   mov ecx,[esi+4]                   -> A = this->field4
//   mov ecx,[ecx+0x70]                -> B = A->field70
//   lea eax,[esi+0x14] ; push eax     -> arg = &this->field14
//   call 0x72ef60                     -> B->Sub(&this->field14)  (thiscall)
//   mov ecx,esi                       -> this
//   pop esi
//   jmp 0x7eac10                      -> tail base::OnCreate(this)

// Name fix (PLAN3 S2_SPLIT26S): the self is Ego_r.pdb / FableWin.pdb ?OnCreate@CTCActionUseBuyHouse@@UAEXXZ (release
//   tc_action_use_buy_house.obj, 29 bytes in Ego_r), the slot-4 override (??_7CTCActionUseBuyHouse@@6B@ 0x01266A7C slot 4 = 0x0072E7F0,
//   rtti-vtables-full.tsv); was the generated non-virtual ?OnCreate@CTCActionUseBuyHouse@@QAEXXZ, which 0x004DC83E and 0x007B2A90 also
//   held. No engine header exists for the class, so the row keeps a local model, now on the shared engine/CTCActionUseBase.h
//   (FABLE_RETAIL_CTCACTIONUSEBASE_ONCREATE: the base OnCreate 0x007EAC10 it tail-calls) and engine/CThing.h (ParentThing +0x04,
//   PeekBaseDef the +0x70 word); its members are the Ego_r CTCActionUseBuyHouse ones (PDef +0x14, WaitingForConfirmation +0x18,
//   HouseQuestion +0x1C).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CTCACTIONUSEBASE_ONCREATE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTCActionUseBase.h"
class CBuyHouseDef;
enum EHouseQuestion { };

class CTCActionUseBuyHouse : public CTCActionUseBase {               // RTTI .?AVCTCActionUseBuyHouse@@ : CTCActionUseBase
public:
    virtual void OnCreate();                                         // slot 4 0x0072E7F0
private:
    CDefPointer<const CBuyHouseDef> PDef;                            // +0x14
    bool WaitingForConfirmation;                                     // +0x18
    EHouseQuestion HouseQuestion;                                    // +0x1c
};

void CTCActionUseBuyHouse::OnCreate()
{
    ParentThing->PeekBaseDef().GetSubDef(&PDef);
    CTCActionUseBase::OnCreate();
}
