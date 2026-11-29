// C3DMeshFileXBoundingSphereChunk::GetChunkDescription  (retail 0x00aa7100)
// virtual CCharString GetChunkDescription() const;  -- returns a CCharString by
// value built from a fixed string literal via CCharString::CCharString(char const*, int).
// Naming (NF491 sr491): self ?GetChunkDescription@C3DMeshFileXBoundingSphereChunk@@UBE?AVCCharString@@XZ -> ?GetChunkDescription@C3DMeshFileXBoundingSphereChunk@@UBE?BVCCharString@@XZ (cv_add ret; SELF_EDIT_CLASSES signature_unique: the one PDB overload)

class CCharString {
public:
    // ctor at 0x0099ebf0 : CCharString(char const* s, int n)
    CCharString(const char* s, long n);
private:
    char* m_p;
};

class C3DMeshFileXBoundingSphereChunk {
public:
    virtual const CCharString GetChunkDescription() const;
};

const CCharString C3DMeshFileXBoundingSphereChunk::GetChunkDescription() const
{
    return CCharString("Bounding Sphere", -1);
}