// Leaf: ?SetCropTaskAsAcceptedByThing@CTCVillage@@QAE_NAAVCVillageTaskPickCrops@@ABVCThing@@@Z
// CTCVillage::SetCropTaskAsAcceptedByThing(CVillageTaskPickCrops& task, const CThing& thing)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00658561, oracle length 37 bytes.
// Grade: landed -- byte-exact (MATCH/RELOCATION_MATCH) and behaviour PASS under the Linux lane
//        (Wine + DDK 13.10.4035 cl.exe, 2026-10-13); the lander's winning pragma, if any, heads the file.
//
// Retail bytes:  push esi ; mov esi,[esp+8] ; mov eax,[esi] ; mov ecx,esi ; call [eax+10h] ; test al,al ; je F ; push [esp+0Ch] ; mov eax,[esi] ; mov ecx,esi ; call [eax+20h] ; mov al,1 ; jmp R ; F: xor al,al ; R: pop esi ; ret 8
// `this` is unused. A crop task can be handed to a villager only if the task's virtual slot 4
// says it is still available; slot 8 then records the acceptor. Returns whether it was accepted.
//
// Lane feedback: byte-exact only under #pragma optimize("s",on) (shared epilogue, pass-through push);
// the lander sweep finds it. MATCH["s"].
#define FABLE_RETAIL_CROP_TASK_UPDATE_PASS24
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CVILLAGETASKPICKCROPS
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_STLP_LIST
#include "engine/CTCBase.h"
#include "engine/CThingObject.h"
#include "engine/CVillageTaskPickCrops.h"
#include "engine/CTCVillage.h"
#pragma optimize("s",on)

bool CTCVillage::SetCropTaskAsAcceptedByThing(CVillageTaskPickCrops& task, const CThing& thing)
{
    if (task.IsTaskAvailable()) {
        task.AssignCreatureToTask(thing);
        return true;
    }
    return false;
}
