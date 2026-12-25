#ifndef FABLE_LIBPK_CDEFAULTALLOCATOR_H
#define FABLE_LIBPK_CDEFAULTALLOCATOR_H
// CDefaultAllocator: the audio library's own allocator, used where the game gives none (0x00C16690, 0x00C166B0, 0x00C166D0). Descriptive class name: libpk has
// no PDB and no RTTI. The base and the two method names are LHA::CAllocator's (PDB). Class table 0x012B2AB8: 0x00C16730, 0x00C16700, 0x00C16720.
#include "engine/LHA_CAllocator.h"
class CDefaultAllocator : public LHA::CAllocator {
public:
    CDefaultAllocator();                            // 0x00C166F0
    virtual ~CDefaultAllocator();                   // 0x00C16620
    virtual void* Malloc(unsigned int size);        // slot 1: 0x00C16700
    virtual void Free(void* block);                 // slot 2: 0x00C16720
};
extern CDefaultAllocator g_DefaultAllocator;        // 0x0143BB34, descriptive
#endif
