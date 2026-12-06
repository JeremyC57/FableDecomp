// CGameScriptInterface::EntitySetThingAsWantingMoney(const CScriptThing&, long) const -- when the scripted thing is alive, set the amount of
//   money it wants on its money-receiver component, adding a CTCMoneyReceiver first when it has none.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0089BB30, length 142 bytes.
// Leaf: ?EntitySetThingAsWantingMoney@CGameScriptInterface@@UBEXABVCScriptThing@@J@Z
// Port (agent BEH30, 2026-12-06; T3 nf437): the row-local CThing_Retail / CTCBase_Retail / CTCMoneyReceiver_Retail / CCharString models and
//   their FABLE_FORCEINLINE lookup helpers replaced by the shared headers, in the form of the landed 0x0089D3A0 EntityAttachToVillage.
//   - thing.IsAlive() / GetPThing() are CScriptThing slots 75 (+0x12C) / 11 (+0x2C) (engine/CScriptThing.h, FABLE_RETAIL_NSCRIPT).
//   - The lookup is FableWin.pdb ??$GetTC@VCTCMoneyReceiver@@@CThing@@QAE_NPAPAVCTCMoneyReceiver@@@Z, expanded as CThing::GetTC
//     (FABLE_RETAIL_CTHING_GETTC_EXPANDED: the bit test `test byte [esi+30h],1` = interface 0x80 TCI_MONEY_RECEIVER, LowerBound 0x0040F020).
//   - The miss path (the class-name string a named local, built before the argument pushes) is ?AddTC@CThing@@QAEPAVCTCBase@@ABVCCharString@@_NPBVCTCParamsBase@@@Z 0x004C9D60 on a CCharString("CTCMoneyReceiver")
//     temporary (ctor 0x0099EBF0 with length -1, dtor 0x0099EAE0).
//   - The +0x0C store is FableWin.pdb ?SetAmountOfMoneyWanted@CTCMoneyReceiver@@QAEXJ@Z (inline). CTCMoneyReceiver has no engine header:
//     declared here over the shared CTCBase (Ego_r.pdb: 0x10 bytes, AmountOfMoneyWanted +0x0C), with FableWin's inline
//     ?StatGetInterfaceType@CTCMoneyReceiver@@SI?AW4ETCInterfaceType@@XZ, as the landed ctor row 0x004D49DD declares it.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCBASE
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterface.h"

class CTCMoneyReceiver : public CTCBase {
public:
    static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType() { return TCI_MONEY_RECEIVER; }
    void SetAmountOfMoneyWanted(long amount) { AmountOfMoneyWanted = amount; }
private:
    long AmountOfMoneyWanted;                                        // +0x0C (Ego_r.pdb)
};

void CGameScriptInterface::EntitySetThingAsWantingMoney(const CScriptThing& thing, long amount) const
{
    if (thing.IsAlive()) {
        CThing* p_thing = thing.GetPThing();
        CTCMoneyReceiver* receiver;
        if (!p_thing->GetTC(&receiver)) {
            CCharString class_name("CTCMoneyReceiver");
            receiver = (CTCMoneyReceiver*)p_thing->AddTC(class_name, false, 0);
        }
        receiver->SetAmountOfMoneyWanted(amount);
    }
}
