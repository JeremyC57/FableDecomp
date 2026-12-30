// CAnimationEntry::GetRotationInAnimationBetweenTimes(float, float, float&) const -- hands the bank index to the file's own function
// Leaf: ?GetRotationInAnimationBetweenTimes@CAnimationEntry@@QBEXMMAAM@Z
// Retail: mov eax,[esp+8]; mov edx,[esp+4]; mov ecx,[ecx]; push eax; push edx;
//         mov edx,[esp+0x14]; call 0x5db6b0; ret 0xc.
// this-in-ecx; loads *this (allocator/first member) into ecx for the callee (also __fastcall),
// edx = 3rd stack arg, stack pushes = 1st and 2nd stack args.
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_ANIMCOMPONENT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CANIMATIONENTRY_GETROTATIONBETWEENTIMES_ONE
#include "engine/CAnimationEntry.h"

namespace {
void __fastcall GetRotationInAnimationBetweenTimes(long bankIndex, float& rotation, float startTime, float endTime);   // 0x005DB6B0, of the same file in retail
}

void CAnimationEntry::GetRotationInAnimationBetweenTimes(float startTime, float endTime, float& rotation) const
{
    ::GetRotationInAnimationBetweenTimes(BankIndex, rotation, startTime, endTime);
}
