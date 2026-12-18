#pragma optimize("s",on)
// CTCVillage::GetBestCrateTaskForThing(const CThing&) -- with no put-down task available there is nothing to hand out; otherwise the best crate task for the villager from the CrateTasks list
// Leaf: ?GetBestCrateTaskForThing@CTCVillage@@QAEPAVCVillageTaskCarryCrate@@ABVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00658EA0, oracle length 35 bytes.
// Retail bytes:  push esi ; mov esi,ecx ; call CTCVillage::IsThereACratePutDownTask ; test al,al ; jne G ; xor eax,eax ; jmp R ; G: lea eax,[esi+60h] ; push eax ; push [esp+0Ch] ; mov ecx,esi ; call <best task in list> ; R: pop esi ; ret 4
// Names: Ego_r.pdb / FableWin.pdb ?GetBestCrateTaskForThing@CTCVillage@@QAEPAVCVillageTaskCarryCrate@@ABVCThing@@@Z (the landed caller 0x00943C20
//   binds it); callees ?IsThereACratePutDownTask@CTCVillage@@QBE_NXZ 0x00658E09 (Ego_r.pdb 0x0069ADDA / FableWin.pdb 0x0216B379, const) and the
//   private const member template CTCVillage::GetBestTaskForThing<CVillageTaskCarryCrate> 0x0065F884 (landed, Ego_r.pdb name set) over
//   CrateTasks +0x60 (the retail 4-byte list). Ego_r orders it right after GetBestPatrolTaskForThing (retail 0x00658E90).
// P2_VIL_4 (2026-12-18): was ?GetBestCrateTaskForThing@CTCVillage_Retail@@QAEPAUCVillageTaskCarryCrateCalls@@PAVCThing@@@Z on a row-local
//   CTCVillage_Retail (pads, CrateTasks_Head, a FindBestCrateTaskForThing stand-in for 0x0065F884); now engine/CTCVillage.h (CRATETASK,
//   GETBESTTASKS, and the new declaration-only CRATEPUTDOWN_DECL), the P2_VIL_3 0x00658E90 form.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CTCVILLAGE_CRATETASK
#define FABLE_RETAIL_CTCVILLAGE_GETBESTTASKS
#define FABLE_RETAIL_CTCVILLAGE_CRATEPUTDOWN_DECL
#include "engine/ETCInterfaceType.h"
#include "engine/CTCVillage.h"

CVillageTaskCarryCrate* CTCVillage::GetBestCrateTaskForThing(const CThing& thing)
{
    if (!IsThereACratePutDownTask())
        return 0;
    return GetBestTaskForThing(thing, CrateTasks);
}
