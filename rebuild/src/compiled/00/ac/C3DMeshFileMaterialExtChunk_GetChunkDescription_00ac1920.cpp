// C3DMeshFileMaterialExtChunk::GetChunkDescription  (retail 0x00ac1920)
// virtual CCharString GetChunkDescription() const;
// Body: constructs a CCharString from a string literal with explicit length -1,
// returning it by value into the hidden struct-return buffer.
// Naming (NF491 sr491): self ?GetChunkDescription@C3DMeshFileMaterialExtChunk@@UBE?AVCCharString@@XZ -> ?GetChunkDescription@C3DMeshFileMaterialExtChunk@@UBE?BVCCharString@@XZ (cv_add ret; SELF_EDIT_CLASSES signature_unique: the one PDB overload)

class CCharString {
public:
    // ctor from (const char*, long length)  -> retail 0x0099ebf0
    CCharString(const char* s, long len);
    CCharString(const CCharString& o);
    ~CCharString();
private:
    char* m_pData;
    int   m_nLength;
    int   m_nAlloc;
};

class C3DMeshFileMaterialExtChunk {
public:
    virtual const CCharString GetChunkDescription() const;
    // enough padding virtuals not required; single virtual is fine for body parity
};

const CCharString C3DMeshFileMaterialExtChunk::GetChunkDescription() const
{
    return CCharString("Extended Material Properties", -1);
}