// CTCTargetingPlayer::SetAsTargetNextThingInDirection(ETargetNextThingMethod)
// Leaf: ?SetAsTargetNextThingInDirection@CTCTargetingPlayer@@QAEXW4ETargetNextThingMethod@1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008023C0, oracle length 26 bytes.
// Grade: landed -- byte-exact (MATCH/RELOCATION_MATCH) and behaviour PASS under the Linux lane
//        (Wine + DDK 13.10.4035 cl.exe, 2026-10-13); the lander's winning pragma, if any, heads the file.
//
// Retail bytes:  mov eax,[esp+4] ; push esi ; mov esi,ecx ; mov byte ptr [esi+3Ch],1 ; mov [esi+40h],eax ; call <frame counter> ; mov [esi+44h],eax ; pop esi ; ret 4
// engine/CTCTargetingPlayer.h (PDB): +0x3C bool TargetNextThing, +0x40 ETargetNextThingMethod
// TargetNextThingMethod, +0x44 long FrameSetAsTargetNextThing. Queues a "target the next thing"
// request and stamps it with the current frame from the global frame counter at 0x0049D870
// (__cdecl, no arguments; its manifest label is a propagated name and is not used here).
// NF549 (2026-11-30; item 3, class move R522-7): was ?SetAsTargetNextThingInDirection@CTCTargetingPlayer_Methods@@QAEXJ@Z (a row-local
//   `_Methods` carrier and a `typedef long` enum); now the member engine/CTCTargetingPlayer.h declares in its retail branch
//   (FABLE_RETAIL_CTCTARGETINGPLAYER + _SETASTARGETNEXTTHINGINDIRECTION, the NF478 opt-in), with the header's nested enum (R489-3).
//   Ego_r.pdb / FableWin.pdb ?SetAsTargetNextThingInDirection@CTCTargetingPlayer@@QAEXW4ETargetNextThingMethod@1@@Z. The typed
//   ETargetNextThingMethod member +0x40 comes from FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST (the landed 0x00802E00 / 0x00804020 branch);
//   without it the branch's opaque `unsigned char[4]` sits at +0x3E (measured: `mov [esi+3Eh],eax`; FOLLOWUP).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCTARGETINGPLAYER
#define FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST
#define FABLE_RETAIL_CTCTARGETINGPLAYER_SETASTARGETNEXTTHINGINDIRECTION
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CTCTargetingPlayer.h"

class CWorld {
public:
    static long __fastcall GetFrame();   // 0x0049D870
};    // 0x0049D870

void CTCTargetingPlayer::SetAsTargetNextThingInDirection(ETargetNextThingMethod method)
{
    this->TargetNextThing = true;
    this->TargetNextThingMethod = method;
    this->FrameSetAsTargetNextThing = CWorld::GetFrame();
}
