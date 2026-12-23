// CTextureMorphs::TransferBinaryIn(CMemoryDataInputStream& stream) -- read a CVectorMap of 24-byte pairs: count, resize, raw block, re-sort if dirty, end marker
// Leaf: ?TransferBinaryIn@CTextureMorphs@@QAEXAAVCMemoryDataInputStream@@@Z
// Name fix (NF382): was CExpressionSet::TransferBinaryIn (its own body is 0x0086F680). The only retail caller is the landed
//   CPersistContext::Transfer<CTextureMorphs> 0x004E7822; Ego_r Transfer<CTextureMorphs> calls CTextureMorphs::TransferBinaryIn and
//   FableWin CPersistTraits<CTextureMorphs>::TransferBinaryIn (inline in retail) does too (tc_register.obj in both donors).
//   The helper types and callee stand-ins keep their landed spellings. Same bytes.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0081B300, length 388 bytes (`ret 4`).
// The manifest label is propagated across the CVectorMap<K,V>::TransferBinaryIn template instances; the
// object is a CVectorMap: a three-pointer vector of 24-byte pairs (+0/+4/+8), the empty comparator (+0xC)
// and the Dirty bool (+0xD) (GOTCHAS wave 25 chunk 159).
// Callees: CMemoryDataInputStream::ReadWithSrcChunkOverflow @ 0x00993CA0 (x3), the pair vector's
//          resize(n, const T&) @ 0x0081D920, std::sort(first, last, comp) @ 0x0081E030 (`__fastcall`,
//          the empty comparator pushed as a dword).
// Shape: inlined ReadULong() for the count (value homed in the dead stream-argument slot), `resize(count, T())`
// with the value-initialised pair as a 6-dword frame temporary, the inlined block read into GetData()
// (the vector's own address when empty), the re-sort of a dirty map, then a trailing marker read whose
// unused result drops the fast-path copy (as in the landed COpinionSet 0x007020D0 / CSimVoice 0x00680950).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_OUTOFLINE_CONVERSION
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE_MESHMORPHSET
#define FABLE_RETAIL_CENGINETEXTUREMORPH_CTORS
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET_ADDTEXTUREMORPH_PASS26
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CRGBCOLOUR_CURSOR_COPY_INLINE_PASS22
#define FABLE_RETAIL_CTCHEROMORPH_TEXTURELAYERS
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_CVECTORMAP_INSERT
#define FABLE_RETAIL_CTEXTUREMORPHS_TRANSFERBINARYIN
#include "fable_compiler.h"
#include "engine/CThing.h"
#include "engine/CTCHeroMorph.h"
extern "C" void* __cdecl memcpy(void* dest, const void* src, unsigned int bytes);
#pragma intrinsic(memcpy)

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
    FABLE_FORCEINLINE unsigned long ReadULong() { unsigned long value; Read(&value, sizeof(value)); return value; }
};

typedef std::pair<EHeroMorphType, CTextureMorphEntry> TMorphPair;
inline TMorphPair* GetData(std::vector<TMorphPair>& a)
{
    if (a.size() > 0)
        return &a[0];
    return reinterpret_cast<TMorphPair*>(&a);
}

void CTextureMorphs::TransferBinaryIn(CMemoryDataInputStream& stream)
{
    unsigned long count = stream.ReadULong();
    Morphs.resize(count, TMorphPair());                       // 0x0081D920
    stream.ReadBlock(GetData(Morphs), Morphs.size() * sizeof(TMorphPair));
    Morphs.Update();                                          // the re-sort of a dirty map: std::sort 0x0081E030, then Dirty = false
    stream.ReadULong();
}
