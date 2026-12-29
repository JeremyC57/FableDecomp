// CTCSkeletalMorph::ClearSkeletalMorphs(long id) -- erases every morph with the id and marks the morphs as changed
// Leaf: ?ClearSkeletalMorphs@CTCSkeletalMorph@@QAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00786580, length 90 bytes (+ int3 padding).
// Callees: std::__copy of the 12-byte CSkeletalMorph @ 0x00786EC0 (first in ecx, last in edx; dest, the iterator tag, which has its home in the
// now dead `id` argument slot, and a literal 0 on the stack), CCharString's destructor @ 0x0099EAE0 on the vacated last element.
// Shape: Morphs (+0x10) is an array of {ID, name, value}; its erase(it) is inline: the tail moves down when there is one, the last element is
// destroyed, and `it` does not advance. Changed (+0x0c) is set once at the end. `it + 1` is a strength-reduced induction variable (ebx).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCSKELETALMORPH_ELEMENT
#define FABLE_RETAIL_CTCSKELETALMORPH_RANDOM_PASS26
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CTCSkeletalMorph.h"

void CTCSkeletalMorph::ClearSkeletalMorphs(long id)
{
    for (CArray<CSkeletalMorph>::iterator it = Morphs.begin(); it != Morphs.end(); ) {
        if (it->ID == id)
            Morphs.erase(it);
        else
            ++it;
    }
    Changed = true;
}
