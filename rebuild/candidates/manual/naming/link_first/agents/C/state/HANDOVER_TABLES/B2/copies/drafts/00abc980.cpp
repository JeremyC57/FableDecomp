// C3DMeshFileSmoothingGroupsChunk::ReadFromFile(CDataInputStream&, unsigned long, CChunkedFileLoader&) -- read the face smoothing-group list: a count, then that many unsigned longs
// Retail: Fable.exe (TLC, VC7.1) @ 0x00ABC980, 289 bytes (virtual, `ret 0Ch`).
// Callees: CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0 (the inlined stream Read's slow path), memmove import
// 0x00BFEAE6 (the inlined clear()'s trivial copy), vector<unsigned long>::reserve 0x009B4030, the reallocating insert
// _M_insert_overflow 0x00464ACE (push_back when full).
// Shape: the count read through a by-value ReadULong() (lands in ebp / the dead `in` slot); FaceGroupsList.clear() as
// STLport erase(begin(), end()) over STLport's own `__copy_trivial` (`last == first ? result : memmove(...) + n`, so VC
// compares the two equal pointers in one register: `cmp eax,eax`); reserve(count); a counted loop (`dec ebp ; jne`) reading each value (the by-value ReadULong() result) and
// push_back'ing it (null-tested placement store, or the overflow insert with a `__true_type` tag and fill length 1).
// The read value and the tag share the dead `in` slot (push ecx frame) only with the body in sight, not expanded, of
// _M_insert_overflow (the const-ref taker of the pushed value).
// Layout: Ego_r.pdb FaceGroupsList +0x10 (CArray<unsigned long>, retail 12-byte {start, finish, end_of_storage}).
// Leaf: ReadFromFile@C3DMeshFileSmoothingGroupsChunk
// NF64 (round 7, q10669): the local CArray<T> stand-in (and its placeholder overflow body) replaced by the shared engine/CArray.h
//   CArray<unsigned long> (Ego_r.pdb FaceGroupsList) with FABLE_RETAIL_STLP_VECTOR (reserve declared): push_back binds
//   ?_M_insert_overflow@?$vector@KV?$allocator@K@std@@@std@@IAEXPAKABKABU__true_type@2@I_N@Z (0x00464ACE) and reserve
//   ?reserve@?$vector@KV?$allocator@K@std@@@std@@QAEXI@Z (0x009B4030).
// Inline-budget: noinline by switch (FABLE_RETAIL_CTHREADEDFILE_ULONG_OVERFLOW_PASS30: auto_inline(off) round the size body) -- vector<unsigned long>::_M_insert_overflow
//   is called, never expanded (home 0x00464ACE, size code); its body must stay in sight: only declared, the bytes of this row differ.
#define FABLE_RETAIL_CTHREADEDFILE_ULONG_OVERFLOW_PASS30   // 0x00464ACE
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27        // 0x00464ACE expands allocate (180 bytes, not 188, without it)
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

struct __true_type { __true_type() {} };

inline void* __copy_trivial(const void* first, const void* last, void* result)
{
    return (last == first) ? result :
        ((char*)memmove(result, first, ((const char*)last - (const char*)first))) + ((const char*)last - (const char*)first);
}

#define FABLE_RETAIL_STLP_VECTOR   // vector::reserve declared (out of line in retail)
#include "engine/CArray.h"

class C3DMeshFileSmoothingGroupsChunk { public:
    virtual void v0();
    unsigned char _base_body[0x0c];        // CChunkedFileChunk: ChunkType[5] + pad + Parent
    CArray<unsigned long> FaceGroupsList;  // +0x10 (Ego_r.pdb CArray<unsigned long>; the shared engine/CArray.h)
    virtual void ReadFromFile(CDataInputStream& in, unsigned long chunkSize, CChunkedFileLoader& loader);
};

void C3DMeshFileSmoothingGroupsChunk::ReadFromFile(CDataInputStream& in, unsigned long chunkSize, CChunkedFileLoader& loader)
{
    unsigned long count = in.ReadULong();
    FaceGroupsList.clear();
    FaceGroupsList.reserve(count);
    for (unsigned long i = 0; i < count; ++i)
        FaceGroupsList.push_back(in.ReadULong());
}
