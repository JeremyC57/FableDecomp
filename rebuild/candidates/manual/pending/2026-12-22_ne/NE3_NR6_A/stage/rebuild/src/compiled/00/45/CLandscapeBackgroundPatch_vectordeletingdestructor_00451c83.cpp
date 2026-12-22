// std::pair<unsigned long, CAnimationEntry>::`scalar deleting destructor'(unsigned int) -- destroy the entry, then operator delete when bit 0 is set
// Leaf: ??_G?$pair@KVCAnimationEntry@@@std@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00451C83; size-optimised TU.
// Identity: called with flag 0 by __destroy_aux<pair<unsigned long, CAnimationEntry>*> 0x00454404 (elements 0x14 bytes); the member at +4 goes
//   through ~CAnimationEntry 0x00450BBA, which releases the counted pointer at its +0x0C (Ego_r.pdb CAnimationEntry::Components).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CANIMATIONENTRY_DTOR_DECL
#include "engine/CAnimationEntry.h"
#pragma optimize("s", on)

template void std::_Destroy(std::pair<unsigned long, CAnimationEntry>*);   // the element destroy of 0x00454404
