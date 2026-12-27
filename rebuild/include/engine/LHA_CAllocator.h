#ifndef FABLE_ENGINE_LHA_CALLOCATOR_H
#define FABLE_ENGINE_LHA_CALLOCATOR_H
// LHA::CAllocator: the memory interface that the game hands to the audio library (RTTI .?AVCAllocator@LHA@@, class table 0x0129D264).
// Ego_r.pdb and FableWin.pdb: virtual destructor, Malloc and Free, in this order; no members.
namespace LHA {
class CAllocator {
public:
    virtual ~CAllocator() { }                       // slot 0
    virtual void* Malloc(unsigned int size) = 0;    // slot 1
    virtual void Free(void* block) = 0;             // slot 2
};
}
#endif
