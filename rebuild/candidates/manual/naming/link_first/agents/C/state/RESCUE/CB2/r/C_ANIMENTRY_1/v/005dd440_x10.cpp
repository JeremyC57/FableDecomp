// CAnimationSet::TransferBinaryIn(CMemoryDataInputStream* stream) -- read the animation count, resize the animation map to it, read each (key, CAnimationEntry) pair, then the default flags / transition time / delay and the default group name
// Leaf: TransferBinaryIn
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005DD440, length 545 bytes (ret 4).
// Callees: CDataInputStream::ReadWithSrcChunkOverflow @ 0x00993CA0 (the slow path of the inlined 4-byte reads, as the
//          landed CPersistTraits<long>::TransferBinaryIn 0x0040FE60), vector<pair<unsigned long, CAnimationEntry> >::resize
//          @ 0x005E39E0 (manifest "vector<CTCInventoryMap::CUIMiniMapMarker>::resize" is a propagated byte twin; 20-byte
//          elements), CAnimationEntry::TransferBinaryIn @ 0x005DD090, CDefString::TransferBinaryIn @ 0x0044FC00.
// Layout: Ego_r.pdb CAnimationSet (36 bytes PDB, 32 retail: the CVectorMap's STLport vector is 12 bytes, so DefaultFlags
//         +0x10, DefaultTransitionTime +0x14, DefaultDelay +0x18, DefaultGroup +0x1c); CAnimationEntry {BankIndex, AnimName,
//         GroupName, Components} 16 bytes (CDefString default -1, CIVCountedPointer default 0, BankIndex uninitialised).
// Naming (NF491 sr491): self ?TransferBinaryIn@CAnimationSet@@QAEXPAVCMemoryDataInputStream@@@Z -> ?TransferBinaryIn@CAnimationSet@@QAEXAAVCMemoryDataInputStream@@@Z (ptr2ref p0; SELF_EDIT_CLASSES signature_unique: the one PDB overload)
#include "fable_compiler.h"
extern "C" void* __cdecl memcpy(void* dest, const void* src, unsigned int bytes);
#pragma intrinsic(memcpy)

class CDataInputStream { friend class CMemoryDataInputStream;
    void ReadWithSrcChunkOverflow(unsigned char* buffer, long size);   // 0x00993CA0 (private: Ego_r ?ReadWithSrcChunkOverflow@CDataInputStream@@AAEXPAEJ@Z)
};
class CMemoryDataInputStream : public CDataInputStream { public:
    void* m_pVtable;                       // +0
    unsigned long m_position;              // +4
    long StreamSize;                       // +8
    const unsigned char* m_pData;          // +0xC  current chunk read pointer
    long SourceChunkStreamPos;             // +0x10
    long m_remaining;                      // +0x14 bytes left in the current chunk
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
};
template <class T> FABLE_FORCEINLINE void PersistTransferBinaryIn(CMemoryDataInputStream* stream, T* out)
{
    T value;
    stream->Read(&value, sizeof(value));
    *out = value;
}

template <class T> FABLE_FORCEINLINE T PersistRead(CMemoryDataInputStream* stream)
{
    T value;
    stream->Read(&value, sizeof(value));
    return value;
}

// Naming (NF438 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x0044FC00 ?TransferBinaryIn@CDefString@@QAEXAAVCDataInputStream@@@Z (was ?TransferBinaryIn@CDefString@@QAEXPAVCMemoryDataInputStream@@@Z)
class CDefString { public:
    long Index;                            // -1 = none
    CDefString() : Index(-1) { }
    void TransferBinaryIn(CDataInputStream&);   // 0x0044FC00
};
class CAnimComponentMap { public:
    virtual void v00();
    virtual void DeleteThis();             // slot 1
    long RefCount;                         // +4
};
class CIVCountedPointeeBase { public:
 virtual ~CIVCountedPointeeBase() { }
 virtual void Delete() const;
 long Release() const { return --IVRefCount; }
 mutable unsigned long IVRefCount;
};
struct CIVCountedPointerAnimComponentMap {
    CIVCountedPointeeBase* P;
    CIVCountedPointerAnimComponentMap() : P(0) { }
    FABLE_FORCEINLINE ~CIVCountedPointerAnimComponentMap()
    {
        CIVCountedPointeeBase* p = P;
        if (p) {
            if (--p->IVRefCount == 0)
                p->Delete();
        }
    }
};
class CAnimationEntry { public:                   // 16 bytes
    long BankIndex;                        // +0x00
    CDefString AnimName;                   // +0x04
    CDefString GroupName;                  // +0x08
    CIVCountedPointerAnimComponentMap Components;   // +0x0c
    void TransferBinaryIn(CMemoryDataInputStream& stream);   // 0x005DD090
};
struct CAnimPair {                         // pair<unsigned long, CAnimationEntry>, 20 bytes
    unsigned long first;
    CAnimationEntry second;
    CAnimPair() : first(0), second() { }
};
struct CAnimVector {                       // STLport vector, 12 bytes
    CAnimPair* _M_start;
    CAnimPair* _M_finish;
    CAnimPair* _M_end_of_storage;
    void resize(unsigned int n, const CAnimPair& x);   // 0x005E39E0
};
class CAnimationSet { public:
    CAnimVector Anims;                     // +0x00 (CVectorMap data)
    long _vectorMapTail;                   // +0x0c
    long DefaultFlags;                     // +0x10
    long DefaultTransitionTime;            // +0x14
    long DefaultDelay;                     // +0x18
    CDefString DefaultGroup;               // +0x1c
    void TransferBinaryIn(CMemoryDataInputStream& stream);
};

// vector::resize stand-in: truncate, or fill the new tail with bitwise copies of x (storage assumed reserved).
#pragma auto_inline(off)
void CAnimVector::resize(unsigned int n, const CAnimPair& x)
{
    CAnimPair* end = _M_start + n;
    for (CAnimPair* p = _M_finish; p < end; ++p)
        {
        const unsigned char* s = (const unsigned char*)&x;
        unsigned char* d = (unsigned char*)p;
        for (unsigned int i = 0; i < sizeof(CAnimPair); ++i)
            d[i] = s[i];
    }
    _M_finish = end;
}
#pragma auto_inline(on)

void CAnimationSet::TransferBinaryIn(CMemoryDataInputStream& stream)
{
    unsigned long count = PersistRead<unsigned long>((&stream));
    Anims.resize(count, CAnimPair());
    for (unsigned long i = 0; i < count; ++i) {
        Anims._M_start[i].first = PersistRead<unsigned long>((&stream));
        Anims._M_start[i].second.TransferBinaryIn(stream);
    }
    PersistTransferBinaryIn((&stream), &DefaultFlags);
    PersistTransferBinaryIn((&stream), &DefaultTransitionTime);
    PersistTransferBinaryIn((&stream), &DefaultDelay);
    DefaultGroup.TransferBinaryIn(*reinterpret_cast<CDataInputStream*>((&stream)));
}