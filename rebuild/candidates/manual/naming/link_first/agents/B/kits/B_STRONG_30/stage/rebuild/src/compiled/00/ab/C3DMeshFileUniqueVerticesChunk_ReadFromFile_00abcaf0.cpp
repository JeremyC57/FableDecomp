// C3DMeshFileUniqueVerticesChunk::ReadFromFile(CDataInputStream&, unsigned long, CChunkedFileLoader&) -- read the unique-vertex index list: a count, then that many unsigned longs
// Retail: Fable.exe (TLC, VC7.1) @ 0x00ABCAF0, 289 bytes (virtual, `ret 0Ch`); byte twin of 0x00ABC980 (the smoothing-groups chunk).
// Callees: CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0 (the inlined stream Read's slow path), memmove import
// 0x00BFEAE6 (the inlined clear()'s trivial copy), vector<unsigned long>::reserve 0x009B4030, the reallocating insert
// _M_insert_overflow 0x00464ACE (push_back when full).
// Shape: the count read through a by-value ReadULong() (lands in ebp / the dead `in` slot); UniqueVerticesList.clear() as
// STLport erase(begin(), end()) over STLport's own `__copy_trivial` (`last == first ? result : memmove(...) + n`, so VC
// compares the two equal pointers in one register: `cmp eax,eax`); reserve(count); a counted loop (`dec ebp ; jne`) reading each value (the by-value ReadULong() result) and
// push_back'ing it (null-tested placement store, or the overflow insert with a `__true_type` tag and fill length 1).
// The read value and the tag share the dead `in` slot (push ecx frame) only with a same-TU noinline stand-in for
// _M_insert_overflow (the const-ref taker of the pushed value).
// Layout: Ego_r.pdb UniqueVerticesList +0x10 (CArray<unsigned long>, retail 12-byte {start, finish, end_of_storage}).
// Leaf: ?ReadFromFile@C3DMeshFileUniqueVerticesChunk@@UAEXAAVCDataInputStream@@KAAVCChunkedFileLoader@@@Z
// Link-first (strong-copy rows, 2026-12-22): the growth path is STLport's own vector<unsigned long>::_M_insert_overflow 0x00464ACE from the shared
//   headers (called out of line), where the row had a stand-in.
//   The chunk class and CDataInputStream come from the shared headers.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_CTHREADEDFILE_ULONG_OVERFLOW_PASS30
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#define FABLE_RETAIL_OCCLUSION_HANDLE_CLEAR_PASS30
#define FABLE_RETAIL_STLP_VECTOR_ULONG_ERASE_COPY_PASS27
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_ALLOCATE_AND_COPY
#define FABLE_RETAIL_STLP_VECTOR_C
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_C3DMESHFILEUNIQUEVERTICESCHUNK
#include "engine/CDataInputStream.h"
#include "engine/C3DMeshFileUniqueVerticesChunk.h"

void C3DMeshFileUniqueVerticesChunk::ReadFromFile(CDataInputStream& in, unsigned long chunkSize, CChunkedFileLoader& loader)
{
    unsigned long count = in.ReadULONG();
    UniqueVerticesList.clear();
    UniqueVerticesList.reserve(count);
    for (unsigned long i = 0; i < count; ++i)
        UniqueVerticesList.push_back(in.ReadULONG());
}