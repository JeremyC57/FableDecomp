// CDefendingCombatantInfo::CCombatRing::GetAttackerProng(const CThingCreatureBase& attacker) -- the prong whose occupier is this creature, else null
// Leaf: ?GetAttackerProng@CCombatRing@CDefendingCombatantInfo@@QAEPAVCProng@2@ABVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006E8790, length 53 bytes (+ int3 padding).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 on each prong's occupier (+0x14 of the 0x1c-byte CProng; Prongs is the vector at +0x10).
// Shape: a plain pointer loop over [begin, end) with the end re-read after each GetPItem call (`mov eax,[edi+14h]`), the attacker argument loaded once (ebx)
// in the loop preheader, `xor eax,eax` for the not-found tail.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PRONG
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_CCOMBATRING_GETATTACKERPRONG_ONE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#include "engine/CThingCreatureBase.h"
#include "engine/C3DVector.h"
#include "engine/CDefendingCombatantInfo.h"

CDefendingCombatantInfo::CProng* CDefendingCombatantInfo::CCombatRing::GetAttackerProng(const CThingCreatureBase& attacker)
{
    for (CProng* prong = Prongs.begin(); prong != Prongs.end(); ++prong) {
        if (prong->POccupier.Get() == &attacker)
            return prong;
    }
    return 0;
}
