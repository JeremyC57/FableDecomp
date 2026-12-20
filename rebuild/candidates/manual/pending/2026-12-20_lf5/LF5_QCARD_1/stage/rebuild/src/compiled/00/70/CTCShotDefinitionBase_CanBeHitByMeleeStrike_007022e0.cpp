// CTCQuestCard::IsVignette() const -- the quest card's def IsVignette flag
// Leaf: ?IsVignette@CTCQuestCard@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007022E0, thiscall: `mov eax,[ecx+0xc] ; mov al,[eax+0x59] ; ret`
//   (PDef +0x0C, CDefPointer<const CQuestCardDef>::operator->, then CQuestCardDef::IsVignette +0x59).
// Name evidence: Ego_r.pdb 0x00723E00 and FableWin.pdb 0x02554AA0 ?IsVignette@CTCQuestCard@@QBE_NXZ; retail symbol map tier P1 (ref);
//   Ego_r order IsCore < IsExclusive < IsOptional < IsVignette = retail 0x00702280 / 0x007022A0 / 0x007022C0 / 0x007022E0. Seven landed
//   callers (0x004B0F10, 0x004B1110, 0x004B1270, 0x004B1340, 0x005FF190, 0x008968C0, 0x00896A30) bind this spelling at 0x007022E0.
//   Was the made-up `?CanBeHitByMeleeStrike@CTCShotDefinitionBase@@UAEEXZ` view (group-1 collision with the real 0x00810F00).
// Defines as the sibling 0x007022F0 IsRouteToAppearOnMinimap row (same TU shape, the same PDef->IsVignette read).
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCQUESTCARD
#define FABLE_RETAIL_CTCQUESTCARD_ACCESSORS
#define FABLE_RETAIL_CTCQUESTCARD_ISVIGNETTE
#define FABLE_RETAIL_CDEFPOINTER_ORIGINAL_DIRECT_DEREF_PASS26
#include "engine/CTCQuestCard.h"

bool CTCQuestCard::IsVignette() const
{
    return PDef->IsVignette;
}
