// C3DAnimFileBoneMaskChunk::GetChunkInfo  (retail 0x00ab0110)
// Virtual const member returning CCharString by value.
// Body: return CCharString("");  (a fixed fourcc/name literal)
// Naming (NF491 sr491): self ?GetChunkInfo@C3DAnimFileBoneMaskChunk@@UBE?AVCCharString@@XZ -> ?GetChunkInfo@C3DAnimFileBoneMaskChunk@@UBE?BVCCharString@@XZ (cv_add ret; SELF_EDIT_CLASSES signature_unique: the one PDB overload)

class CCharString {
public:
    CCharString(const char* s, long len = -1);
    char* m_p;
};

class C3DAnimFileBoneMaskChunk {
public:
    virtual const CCharString GetChunkInfo() const;
};

const CCharString C3DAnimFileBoneMaskChunk::GetChunkInfo() const
{
    return CCharString("");
}