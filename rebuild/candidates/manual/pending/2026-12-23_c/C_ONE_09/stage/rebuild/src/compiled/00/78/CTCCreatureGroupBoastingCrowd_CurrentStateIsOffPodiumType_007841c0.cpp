// CTCCreatureGroupBoastingCrowd::CurrentStateIsOffPodiumType()
// Leaf: ?CurrentStateIsOffPodiumType@CTCCreatureGroupBoastingCrowd@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007841C0, oracle length 41 bytes.
// Grade: landed -- byte-exact (MATCH/RELOCATION_MATCH) and behaviour PASS under the Linux lane
//        (Wine + DDK 13.10.4035 cl.exe, 2026-10-13); the lander's winning pragma, if any, heads the file.
//
// Retail bytes:  mov eax,[ecx+2Ch] ; test eax,eax ; je T ; cmp eax,1 ; je T ; cmp eax,7 ; je T ; cmp eax,8 ; je T ; cmp eax,9 ; je T ; cmp eax,0Ah ; je T ; xor eax,eax ; ret ; T: mov eax,1 ; ret
// Layout: engine/CTCCreatureGroupBoastingCrowd.h, CrowdState at +0x2C. The states 0, 1 and 7..10 are those with the hero off the podium.
#define FABLE_RETAIL_CTCBOASTINGCROWDCONTROL
#define FABLE_RETAIL_CROWD_STATE_PASS33
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/ETCInterfaceType.h"
#include "engine/CTCCreatureGroupBoastingCrowd.h"

bool CTCCreatureGroupBoastingCrowd::CurrentStateIsOffPodiumType() const
{
    return CrowdState == EBCS_OFFLINE || CrowdState == EBCS_ANTICIPATION || CrowdState == EBCS_WELL_WISHES || CrowdState == EBCS_ILL_WISHES
        || CrowdState == EBCS_ANNOYED_NO_BOASTING || CrowdState == EBCS_HERO_ATTACKED_CROWD;
}
