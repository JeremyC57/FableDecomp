// Leaf: ?GetTexturesInUse@CPreallocTexturePool@@QBEKK@Z
// CPreallocTexturePool::GetTexturesInUse(unsigned long) const -- count the pool's allocated textures that were used within the given number of frames
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A69ED0, length 61 bytes.
// Callees: CResource::GetUnusedFrames @ 0x009FBF70 (landed). Ego_r.pdb ?GetTexturesInUse@CPreallocTexturePool@@QBEKK@Z.
// Layout (Ego_r.pdb, retail CArray 12 bytes): Count +0x3c, Textures (CArray<CIVCountedPointer<
// CManagedTextureData> >, one word per entry) +0x48; CManagedTextureData::Allocated +0x48.
// Shape: `if (Textures[i]->Allocated && reinterpret_cast<const CResource*>(Textures[i].operator->())->GetUnusedFrames() <= maxUnusedFrames) ++inUse;` with the
// limit in ebp, Count re-read at the bottom, unsigned `ja`.
#define FABLE_RETAIL_CRESOURCE_FLAT_GETUNUSEDFRAMES_ONE
#include "engine/CResource.h"
#include "engine/CManagedTextureData.h"

template <class T> class CIVCountedPointer { public:               // intrusive counted pointer: one word
    T* Data;
    T* operator->() const { return Data; }
};

#include "engine/CArray.h"

struct CPreallocTexturePool {
    void*                                        __vftable; // +0x00
    unsigned char                                _pad04[0x38];
    unsigned long                                Count;     // +0x3c
    unsigned long                                MaxSize;   // +0x40
    long                                         PoolIndex; // +0x44
    CArray<CIVCountedPointer<CManagedTextureData> > Textures; // +0x48
    unsigned long GetTexturesInUse(unsigned long maxUnusedFrames) const;
};

unsigned long CPreallocTexturePool::GetTexturesInUse(unsigned long maxUnusedFrames) const
{
    unsigned long inUse = 0;
    for (unsigned long i = 0; i < Count; ++i) {
        if (Textures[i]->Allocated && reinterpret_cast<const CResource*>(Textures[i].operator->())->GetUnusedFrames() <= maxUnusedFrames)
            ++inUse;
    }
    return inUse;
}