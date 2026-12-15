// CMirroredTextureHighlightsChunk::WriteToFile(CDataOutputStream& stream) -- write the vertex index count then each index of TriangleVertexIndexList (begin +0x10, end +0x14) as a 4-byte word
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AC4F50, length 59 bytes.
// Callees: CDataOutputStream::WriteULONG @ 0x00993EA0 (labelled WriteCBYTE, propagated; thiscall with one dword, `ret 4`). Vtable slot 8 of CMirroredTextureHighlightsChunk. Shape: the count in esi (signed pointer difference), the stream in ebp, an unsigned counted loop re-reading the begin pointer each pass, `ret 8` (a second, unused argument).
// Leaf: ?WriteToFile@CMirroredTextureHighlightsChunk@@UBEXAAVCDataOutputStream@@AAVCChunkedFileSaver@@@Z
// Name fix (PLAN3 S2_E2U, RTTI vtable slot + Ego_r.pdb): the member is virtual in retail (its vftable slot, RTTI class CMirroredTextureHighlightsChunk); the local model
//   declares it const, with the PDB second parameter `CChunkedFileSaver&` (forward-declared; the body does not read it); it was already virtual.
class CDataOutputStream { public:
public:
    void WriteULONG(unsigned long);   // 0x00993EA0
};

class CChunkedFileSaver;
class CMirroredTextureHighlightsChunk { public:
    virtual void v00();
    long           m_4;
    long           m_8;
    long           Parent;
    unsigned long* m_pIndexBegin;                  // +0x10 TriangleVertexIndexList (CArray<unsigned long>): begin
    unsigned long* m_pIndexEnd;                    // +0x14 end
    unsigned long* m_pIndexCapacity;               // +0x18
    long           m_1c;                           // +0x1c
    virtual void WriteToFile(CDataOutputStream& stream, CChunkedFileSaver& saver) const;
};

void CMirroredTextureHighlightsChunk::WriteToFile(CDataOutputStream& stream, CChunkedFileSaver&) const
{
    unsigned long count = m_pIndexEnd - m_pIndexBegin;
    stream.WriteULONG(count);
    for (unsigned long i = 0; i < count; ++i)
        stream.WriteULONG(m_pIndexBegin[i]);
}