// CParentDefClassBase::InternalSaveBinary(CDataOutputStream&) -- write the CDefClassBase flag bits, re-sort the sub-def info map if it is dirty, then write its count and every (index, sub-def info) entry
// Leaf: ?InternalSaveBinary@CParentDefClassBase@@UAEXAAVCDataOutputStream@@@Z
// Name fix (NF380): 0x00993E50 is CDataOutputStream::WriteUBYTE (retail has the UBYTE / SBYTE / CBYTE writers at 0x00993E50 / 60 / 70 in Ego_r and FableWin object order; the FableWin caller calls WriteUBYTE). Was WriteCBYTE(char).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009B0200, length 224 bytes. Virtual: slot 21 of
// CParentDefClassBase's vtable 0x01230CBC.
// Callees: CDataOutputStream::WriteUBYTE(unsigned char) @ 0x00993E50 (x3, the inlined CDefClassBase part -- its
//          out-of-line twin is 0x009ACAB0), WriteUShort @ 0x00993E80 (entry count), WriteULong @ 0x00993EA0
//          (key), WriteLong @ 0x00993EB0 (x2, the two CSubDefInfo fields); the SGI sort of 12-byte
//          elements @ 0x009B84C0 (__fastcall first/last, comparator by value; the landed body is
//          Sort_SElement12_009b84c0, its label "make_heap_partial" is propagated).
// Layout: the retail base is packed (engine/CParentDefClassBase.h: InstantiationName +0x25, SubDefInfoMap
// +0x29); the retail CVectorMap is a 12-byte vector (+0x29 first, +0x2d last, +0x31 end) followed by
// its 1-byte comparator (+0x35) and the "needs sorting" flag (+0x36).
// Shape: base call inlined; CVectorMap::Sort() inline (sort + clear the flag); the count is the
// signed 12-byte element difference; the loop re-reads the vector start for the key and again for the
// value, whose two longs are written through a reference.
class CDataOutputStream { public:
    void WriteUBYTE(unsigned char value);                   // 0x00993E50
    void WriteUWORD(unsigned short value);        // 0x00993E80
public:
    void WriteSLONG(long);   // 0x00993EB0
    void WriteULONG(unsigned long);   // 0x00993EA0
};

#define FABLE_RETAIL_STLP_SORT_FASTCALL   // std::sort 0x009B84C0 is called
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"

#pragma pack(push, 1)
class CDefClassBase { public:
    class CSubDefInfo { public:                    // Ego_r.pdb, 8 bytes
        long DefIndex;
        long OriginalParentDefIndex;
        void Save(CDataOutputStream& stream) const
        {
            stream.WriteSLONG(DefIndex);
            stream.WriteSLONG(OriginalParentDefIndex);
        }
    };
    virtual void v00();
    unsigned char       _body[0x20];               // +0x04 .. +0x24: CResource links, PDefManager, GlobalIndex
    unsigned char       Setup : 1;                 // +0x24 bit 0
    unsigned char       Template : 1;              // +0x24 bit 1
    unsigned char       DefaultValsApplied : 1;    // +0x24 bit 2
    virtual void InternalSaveBinary(CDataOutputStream& stream)
    {
        stream.WriteUBYTE(Setup);
        stream.WriteUBYTE(Template);
        stream.WriteUBYTE(DefaultValsApplied);
    }
};

typedef std::pair<unsigned long, CDefClassBase::CSubDefInfo> CSubDefInfoPair;                      // 12 bytes
typedef CKeyPairCompareLess<unsigned long, CDefClassBase::CSubDefInfo> CSubDefKeyCompare;

struct CSubDefInfoMap {                            // CVectorMap<unsigned long, CSubDefInfo, ...>
    CSubDefInfoPair*  m_first;                     // +0x00
    CSubDefInfoPair*  m_last;                      // +0x04
    CSubDefInfoPair*  m_end;                       // +0x08
    CSubDefKeyCompare m_comp;                      // +0x0c
    bool              m_needsSort;                 // +0x0d
    void Sort()
    {
        if (m_needsSort) {
            std::sort(m_first, m_last, m_comp);
            m_needsSort = false;
        }
    }
    long size() const { return m_last - m_first; }
    CSubDefInfoPair& operator[](unsigned long i) { return m_first[i]; }
};

class CParentDefClassBase : public CDefClassBase { public:
    long           InstantiationName_TablePos;     // +0x25
    CSubDefInfoMap SubDefInfoMap;                  // +0x29
    virtual void InternalSaveBinary(CDataOutputStream& stream);
};
#pragma pack(pop)

void CParentDefClassBase::InternalSaveBinary(CDataOutputStream& stream)
{
    CDefClassBase::InternalSaveBinary(stream);
    SubDefInfoMap.Sort();
    unsigned long count = SubDefInfoMap.size();
    stream.WriteUWORD((unsigned short)count);
    for (unsigned long i = 0; i < count; ++i) {
        stream.WriteULONG(SubDefInfoMap[i].first);
        SubDefInfoMap[i].second.Save(stream);
    }
}