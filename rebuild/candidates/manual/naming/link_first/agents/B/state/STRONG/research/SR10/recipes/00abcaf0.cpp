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
// Leaf: ReadFromFile@C3DMeshFileUniqueVerticesChunk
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
extern "C" void* __cdecl memcpy(void* dest, const void* src, unsigned int bytes);
extern "C" void* __cdecl memmove(void* dest, const void* src, unsigned int bytes);   // 0x00BFEAE6
#pragma intrinsic(memcpy)

class CChunkedFileLoader;
class CDataInputStream { public:
    virtual void v0(); virtual void v1();
    virtual unsigned long GetPosition();               // slot 2 (+0x08)
    unsigned long m_position;              // +4
    long StreamSize;
    const unsigned char* m_pData;          // +0xC
    long SourceChunkStreamPos;
    long m_remaining;                      // +0x14
    static FABLE_FORCEINLINE bool IsValidPosition(__int64 position) { return position >= 0 && position <= 0x7fffffff; }
    FABLE_FORCEINLINE void Read(void* buffer, long size)
    {
        __int64 newPosition = (__int64)(m_position + size);
        if (!IsValidPosition(newPosition))
            return;
        if (m_remaining >= size) {
            memcpy(buffer, m_pData, size);
            m_pData += size;
            m_remaining -= size;
            m_position += size;
        }
        else
            ReadWithSrcChunkOverflow((unsigned char*)buffer, size);
    }
    FABLE_FORCEINLINE unsigned long ReadULong() { unsigned long value; Read(&value, sizeof(value)); return value; }
private:
    void ReadWithSrcChunkOverflow(unsigned char*, long);   // 0x00993CA0
};

#include "engine/CArray.h"

class C3DMeshFileUniqueVerticesChunk { public:
    virtual void v0();
    unsigned char _base_body[0x0c];        // CChunkedFileChunk: ChunkType[5] + pad + Parent
    CArray<unsigned long> UniqueVerticesList;  // +0x10
    virtual void ReadFromFile(CDataInputStream& in, unsigned long chunkSize, CChunkedFileLoader& loader);
};

void C3DMeshFileUniqueVerticesChunk::ReadFromFile(CDataInputStream& in, unsigned long chunkSize, CChunkedFileLoader& loader)
{
    unsigned long count = in.ReadULong();
    UniqueVerticesList.clear();
    UniqueVerticesList.reserve(count);
    for (unsigned long i = 0; i < count; ++i)
        UniqueVerticesList.push_back(in.ReadULong());
}