// C3DMeshFileXTriangleStripChunk::GetChunkDescription -- retail 0x00aa7280
// Returns a CCharString by value built from a fixed literal with length -1.
// Naming (NF491 sr491): self ?GetChunkDescription@C3DMeshFileXTriangleStripChunk@@UBE?AVCCharString@@XZ -> ?GetChunkDescription@C3DMeshFileXTriangleStripChunk@@UBE?BVCCharString@@XZ (cv_add ret; SELF_EDIT_CLASSES signature_unique: the one PDB overload)

class CCharString {
public:
    CCharString(const char* s, long n);   // out-of-line ctor (retail 0x99ebf0)
private:
    char* m_p;
    int   m_len;
    int   m_cap;
};

class C3DMeshFileXTriangleStripChunk {
public:
    virtual const CCharString GetChunkDescription() const;
};

const CCharString C3DMeshFileXTriangleStripChunk::GetChunkDescription() const
{
    return CCharString("Triangle Strip", -1);
}