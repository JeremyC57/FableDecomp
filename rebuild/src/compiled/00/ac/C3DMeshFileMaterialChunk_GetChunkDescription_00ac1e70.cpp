// C3DMeshFileMaterialChunk::GetChunkDescription
// retail 0x00ac1e70 : returns CCharString by value ("...const string literal...")
// Naming (NF491 sr491): self ?GetChunkDescription@C3DMeshFileMaterialChunk@@UBE?AVCCharString@@XZ -> ?GetChunkDescription@C3DMeshFileMaterialChunk@@UBE?BVCCharString@@XZ (cv_add ret; SELF_EDIT_CLASSES signature_unique: the one PDB overload)

class CCharString {
public:
    // ctor takes (const char*, int) ; second defaults to -1 at call sites
    CCharString(const char* s, long n);
    CCharString(const CCharString& o);
    ~CCharString();
private:
    char* m_p;
};

// The string literal lives at 0x129ef0c in retail. Content is irrelevant to
// codegen shape; use a plausible chunk-description literal.
class C3DMeshFileMaterialChunk {
public:
    virtual const CCharString GetChunkDescription() const;
};

const CCharString C3DMeshFileMaterialChunk::GetChunkDescription() const
{
    return CCharString("Material Description", -1);
}