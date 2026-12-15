// CMirroredTextureHighlightsChunk::GetChunkDescription  (retail 0x00a9d310)
// __fastcall, returns CCharString by value (hidden retbuf as first stack arg).
// Body: return CCharString("...", -1);  -- 'this' unused.
// Leaf: ?GetChunkDescription@CMirroredTextureHighlightsChunk@@UBE?BVCCharString@@XZ
// Name fix (PLAN3 S2_E2T, RTTI vtable slot + Ego_r.pdb): the member is virtual in retail (its vftable slot, RTTI class CMirroredTextureHighlightsChunk); the local model
//   declares it public virtual const, returning const CCharString (the unused data word stays after the vptr).

class CCharString {
public:
    CCharString(const char *s, long n);   // 0x0099ebf0, out-of-line ctor
private:
    char *m_p;
};

class CMirroredTextureHighlightsChunk {
public:
    virtual const CCharString GetChunkDescription() const;
    int m_dummy;
};

const CCharString CMirroredTextureHighlightsChunk::GetChunkDescription() const
{
    return CCharString("Mirrored Texture Triangle List", -1);
}