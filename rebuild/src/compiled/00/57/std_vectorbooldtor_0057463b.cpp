// Leaf: @FableVectorBool_dtor_0057463b@4
#pragma optimize("s",on)
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE_PROCESSEXPERIENCEACTION_DECL
#include "rebuild_abi.h"
#include "engine/CTCInventoryExperience.h"

// std::vector<bool, std::allocator<bool>>::~vector() -- retail 0x0057463b
//
// Layout (from retail bytes 838904020000ffe9efdfffff):
//   or  dword ptr [ecx+0x204], 0xffffffff   ; invalidate/poison a member slot
//   jmp 0x00572636                           ; CTCInventoryExperience::ProcessExperienceAction; no further code
//                                             ; after -- a real, expressible
//                                             ; tail call in C++, not asm.
//
// The "or reg/mem, -1" idiom always yields -1 regardless of prior contents,
// so it is semantically an unconditional assignment of 0xffffffff to that
// dword slot (commonly a sentinel/"already destroyed" pattern for the vector
// storage pointer/size pair in this local vector<bool> layout).

struct FableVectorBool
{
    unsigned char bytes[0x208];
};

// The tail call goes to CTCInventoryExperience::ProcessExperienceAction 0x00572636 (landed). The object is therefore that class and not a vector<bool>;
// the row's own name is an old stand-in.
extern "C" void FABLE_FASTCALL
FableVectorBool_dtor_0057463b(FableVectorBool* this_)
{
    *reinterpret_cast<unsigned long*>(this_->bytes + 0x204) = 0xfffffffful;
    ((CTCInventoryExperience*)this_)->ProcessExperienceAction();
}