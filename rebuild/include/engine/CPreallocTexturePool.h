#ifndef FABLE_ENGINE_CPREALLOCTEXTUREPOOL_H
#define FABLE_ENGINE_CPREALLOCTEXTUREPOOL_H
// The retail pool derives from CResourceList and occupies 0x54 bytes.
// Ego_r records the same member offsets and a 16-byte vector instead of retail's 12.
#include "engine/CResourceList.h"
#include "engine/CManagedTextureData.h"
#include "engine/CIVCountedPointer.h"
#include "engine/CArray.h"

class CPreallocTexturePool : public CResourceList {
public:
    CPreallocTexturePool();                                             // 0x00A6A330
#ifdef FABLE_RETAIL_CPREALLOCTEXTUREPOOL_COMPGEN_DTOR
    // Opt-in (row 0x00A6A360 and its file): Ego_r.pdb and FableWin.pdb mark the destructor as the compiler's, so the class declares none.
    void Initialise(unsigned long pool_index, unsigned long max_size, unsigned long count);   // 0x00A6A540
#else
    virtual ~CPreallocTexturePool();
#endif
    CManagedTextureData* Allocate();                                    // 0x00A69830
#ifdef FABLE_RETAIL_CPREALLOCTEXTUREPOOL_FRAMEEND
    // Opt-in (N1_IDD, rows 0x00A696B0 / 0x00A696C0 and their unit 0x00A698B0): Ego_r.pdb / FableWin.pdb ?FrameEnd@CPreallocTexturePool@@QAEXXZ
    // and ?GetTextureCount@CPreallocTexturePool@@QBEKXZ, defined out of line in lib_texture_manager_2.cpp (Ego_r procs 1 / 2, FableWin 27 / 28;
    // retail keeps both unreferenced bodies). FrameEnd forwards to CResourceList::FrameEnd. Declarations only: no layout change.
    void FrameEnd();                                                    // 0x00A696B0
    unsigned long GetTextureCount() const;                              // 0x00A696C0
#endif
    bool ResizePool(unsigned long new_size);
    unsigned long GetTexturesAllocated() const
    {
        unsigned long allocated = 0;
        for (unsigned long c1 = 0; c1 < Count; ++c1) {
            if (PeekTextureData(c1).IsAllocated())
                ++allocated;
        }
        return allocated;
    }

private:
    CManagedTextureData& GetTextureData(unsigned long index) { return *Textures[index]; }
    const CManagedTextureData& PeekTextureData(unsigned long index) const { return *Textures[index]; }
    unsigned long Count;
    unsigned long MaxSize;
    long PoolIndex;
    CArray<CIVCountedPointer<CManagedTextureData> > Textures;
};
FABLE_STATIC_ASSERT_AT(34, sizeof(CPreallocTexturePool) == 0x54);
#endif
