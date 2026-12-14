// CReactionFrequencyTraits_LinearTime::CReactionFrequencyTraits_LinearTime(float minWait, float maxWait) -- vtable, MinWait = minWait, WaitRange = maxWait - minWait
// Leaf: ??0CReactionFrequencyTraits_LinearTime@@QAE@MM@Z
// Flags: /O2 /Oy /W3
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006FF9A0, length 29 bytes: fld [esp+8] ; mov eax,ecx ; fsub [esp+4] ; mov ecx,[esp+4] ;
//   mov dword ptr [eax],offset vftable(0x01264B64) ; mov [eax+4],ecx ; fstp [eax+8] ; ret 8.
// Name: Ego_r + FableWin ??0CReactionFrequencyTraits_LinearTime@@QAE@MM@Z. Pass 33 kit g55 respelled the landed row from its row-local
//   polymorphic model CReactionFrequencyTraits_LinearTimeRetail (NAME_FIXES) onto the shared engine/CReactionFrequencyTraits_LinearTime.h
//   class chain (body: Codex pass 33 respell unit, read as data); the vftable it stores is now ??_7CReactionFrequencyTraits_LinearTime@@6B@.
#define FABLE_RETAIL_REACTIONFREQUENCYTRAITS_CLASS_CHAIN_PASS24
#define FABLE_RETAIL_OPINION_STRENGTH_PASS26
#include "engine/CReactionFrequencyTraits_LinearTime.h"

CReactionFrequencyTraits_LinearTime::CReactionFrequencyTraits_LinearTime(float minWait, float maxWait)
    : MinWait(minWait), WaitRange(maxWait - minWait)
{
}
