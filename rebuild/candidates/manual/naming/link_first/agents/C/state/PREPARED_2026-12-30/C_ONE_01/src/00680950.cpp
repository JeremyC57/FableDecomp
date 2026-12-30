// CSimVoice::TransferBinaryIn(CMemoryDataInputStream*) -- read the voice count, resize Voices and read the (type, voice) pairs in one block
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00680950, length 240 bytes (`ret 4`).
// Catalog label "C3DMeshFileXTriangleStripChunk::ReadFromFile" is a propagated byte twin: the only caller is the
// CSimVoice transfer helper 0x00464B9A (load mode, `push [ctx+0x24]` stream, ecx = the CSimVoice at
// CSimVoicesDef+0x3c, reached from CSimVoicesDef::Transfer 0x00464B8A); PDB CSimVoice has Voices
// (CVectorMap<EReactionSpeechType,long>) at +8.
// Callees: CMemoryDataInputStream::ReadWithSrcChunkOverflow @ 0x00993CA0, the pair vector's resize(n) @ 0x00681340
// (catalog "vector<std::pair<CCharString...>>::resize", one argument).
// Shape: an inlined 4-byte ReadULong() for the count (local in the dead argument slot), `resize(count)`, then the
// inlined block Read of the landed 0x00AA48D0 into GetData() (array address when empty). GetData and the byte
// count each recompute size() here (8-byte elements: no common `sar` to share).
// Leaf: ?TransferBinaryIn@CSimVoice@@QAEXAAVCMemoryDataInputStream@@@Z
// NF543 (2026-11-30; item 2, NF542 screen: a text definer of the new self, see the compiled census): the self ?TransferBinaryIn@CSimVoice@@QAEXPAVCMemoryDataInputStream@@@Z respelled to the Ego_r.pdb / FableWin.pdb spelling
//   ?TransferBinaryIn@CSimVoice@@QAEXAAVCMemoryDataInputStream@@@Z (pointer -> reference; R489-3: never null-tested, reassigned or indexed); the only caller 0x00464B9A already binds it. Old spelling bound by this row only (tracker rec).
#include "stlport/fable_containers.h"
#include "fable_compiler.h"
enum EReactionSpeechType;
template <> void std::vector<std::pair<EReactionSpeechType, long>, std::allocator<std::pair<EReactionSpeechType, long> > >::resize(unsigned int);   // 0x00681340
extern "C" void* __cdecl memcpy(void* dest, const void* src, unsigned int bytes);
#pragma intrinsic(memcpy)

class CChunkedFileLoader;
// CMemoryDataInputStream (retail CMemoryDataInputStream layout, as in the landed 0x00701990 / 0x007AD7F0):
// +4 read position, +0xC current chunk read pointer, +0x14 bytes left in the chunk.
class CDataInputStream { friend class CMemoryDataInputStream;
    void ReadWithSrcChunkOverflow(unsigned char* buffer, long size);   // 0x00993CA0 (private: Ego_r ?ReadWithSrcChunkOverflow@CDataInputStream@@AAEXPAEJ@Z)
};
class CMemoryDataInputStream { public:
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
            ((CDataInputStream*)this)->ReadWithSrcChunkOverflow((unsigned char*)buffer, size);
    }
    FABLE_FORCEINLINE void ReadBlock(void* buffer, long size)
    {
        if (size <= 0)
            return;
        __int64 newPosition = (__int64)(m_position + size);
        if (newPosition < 0 || newPosition > 0x7fffffff)
            return;
        if (size <= m_remaining) {
            memcpy(buffer, m_pData, size);
            m_pData += size;
            m_remaining -= size;
            m_position += size;
        }
        else
            ((CDataInputStream*)this)->ReadWithSrcChunkOverflow((unsigned char*)buffer, size);
    }
    // The typed readers return by value: their locals live in dead argument slots, and an unused result
    // (a skipped version word) loses its fast-path copy entirely.
    FABLE_FORCEINLINE unsigned long ReadULong() { unsigned long value; Read(&value, sizeof(value)); return value; }
    FABLE_FORCEINLINE long ReadLong() { long value; Read(&value, sizeof(value)); return value; }
    FABLE_FORCEINLINE float ReadFloat() { float value; Read(&value, sizeof(value)); return value; }
    FABLE_FORCEINLINE bool ReadBool() { unsigned char value; Read(&value, sizeof(value)); return value != 0; }
};

struct CVoiceEntry {                      // pair<EReactionSpeechType, long>
    long first; long second;
};
template<class T> class CArray { public:                       // retail CArray<T>: begin/end/capacity
    T* m_begin; T* m_end; T* m_capacity;
    unsigned long size() const { return (unsigned long)(m_end - m_begin); }
};
template<class T> inline T* GetData(CArray<T>& a)
{
    if (a.size() > 0)
        return a.m_begin;
    return reinterpret_cast<T*>(&a);
}

class CSimVoice { public:
    unsigned char _00[8];                  // +0x00
    CArray<CVoiceEntry> Voices;            // +0x08 CVectorMap<EReactionSpeechType,long> storage
    void TransferBinaryIn(CMemoryDataInputStream& stream);
};

void CSimVoice::TransferBinaryIn(CMemoryDataInputStream& stream)
{
    unsigned long count = stream.ReadULong();
    reinterpret_cast<std::vector<std::pair<EReactionSpeechType, long>, std::allocator<std::pair<EReactionSpeechType, long> > >&>(Voices).resize(count);
    stream.ReadBlock(GetData(Voices), Voices.size() * sizeof(CVoiceEntry));
}
