#ifndef FABLE_ENGINE_CBBBSOUNDALLOCATOR_H
#define FABLE_ENGINE_CBBBSOUNDALLOCATOR_H
// The two allocators that the game's sound manager hands to the audio library (RTTI .?AVCBBBSoundAllocator@@ and .?AVCBBBSoundPhysicalAllocator@@, both
// derived from LHA::CAllocator). Class tables 0x0129D294 and 0x0129D2A4, three slots each. Malloc and Free are the virtual functions of the base in
// Ego_r.pdb and FableWin.pdb; no member.
#include "engine/LHA_CAllocator.h"
class CBBBSoundAllocator : public LHA::CAllocator {
public:
    CBBBSoundAllocator() { }
    virtual void* Malloc(unsigned int size);        // slot 1; 0x00A3F960
    virtual void Free(void* block);                 // slot 2; 0x00A3F970
};
class CBBBSoundPhysicalAllocator : public LHA::CAllocator {
public:
    CBBBSoundPhysicalAllocator() { }
    virtual void* Malloc(unsigned int size);        // slot 1; 0x00A3F990
    virtual void Free(void* block);                 // slot 2; 0x00A3F9A0
};
#endif
