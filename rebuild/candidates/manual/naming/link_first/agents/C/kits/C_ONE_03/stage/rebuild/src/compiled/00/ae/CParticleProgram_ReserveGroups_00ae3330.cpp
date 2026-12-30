// CParticleProgram::ReserveGroups(unsigned long) -- reserves the same element count in the two 16-byte-element vectors at +0xFC and +0x108
// Leaf: ?ReserveGroups@CParticleProgram@@QAEXK@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AE3330, 37 bytes (+11 int3 padding). Callee: the 16-byte-element
// std::vector<C3DGroup2>::reserve(n) @ 0x00AE80F0 (naming wave 11) (manifest "Container_Reserve": compares (end_of_storage-first)>>4 with n and
// reallocates through malloc(n << 4)), called on two adjacent 12-byte vectors (+0xFC, +0x108).
// Label: the manifest's "CSpellContainerList::AddChild" is a propagated name over byte-identical two-member forwarders;
// this body's only caller is 0x00AC3E80 (render module), and the callee is a vector reserve, so the owner is modelled
// descriptively. Shape: the argument is loaded once into edi and pushed for both calls; `this` lives in esi.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CPARTICLEPROGRAM_PASS22_CLEARGROUPS
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY   // the deleter is the landed row (CParticleProgram 0x00AC3FD0): only declared here
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#include "engine/CMemoryDataInputStream.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_C3DGROUP2
#define FABLE_RETAIL_C3DPRIMITIVE2_LOADER                    // declares CountSubChunksOfType 0x00AA7EA0 and C3DGroup2(const C3DMeshFileGroupChunk&) 0x00AC4150
#define FABLE_RETAIL_C3DMESHFILECLOTHCHUNK
#define FABLE_RETAIL_C3DMESHFILECLOTHCHUNK_CONTENTS
#include "engine/C3DMeshFileClothChunk.h"
#include "engine/C3DGroup2.h"
#define FABLE_RETAIL_CPARTICLEPROGRAM
#define FABLE_RETAIL_CPARTICLEPROGRAM_READ_PASS24            // declares ReadFromFile 0x00AE3C30
#define FABLE_RETAIL_CPARTICLEPROGRAM_ADDGROUP
#include "engine/CParticleProgram.h"

void CParticleProgram::ReserveGroups(unsigned long count)
{
    SimGroups.reserve(count);
    NonSimGroups.reserve(count);
}
