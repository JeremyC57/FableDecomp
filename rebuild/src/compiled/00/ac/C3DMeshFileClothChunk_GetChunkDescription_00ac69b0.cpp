// C3DMeshFileClothChunk::GetChunkDescription
// Retail 0x00ac69b0 - virtual, returns CCharString by value from a string literal.
// Naming (NF491 sr491): self ?GetChunkDescription@C3DMeshFileClothChunk@@UBE?AVCCharString@@XZ -> ?GetChunkDescription@C3DMeshFileClothChunk@@UBE?BVCCharString@@XZ (cv_add ret; SELF_EDIT_CLASSES signature_unique: the one PDB overload)

class CCharString {
public:
    // (const char*, long length = -1) constructor; out-of-line (matches call 0x99ebf0)
    CCharString(const char* s, long len);
    CCharString(const CCharString& o);
    ~CCharString();
private:
    char* m_data;
};

class C3DMeshFileClothChunk {
public:
    virtual const CCharString GetChunkDescription() const;
};

const CCharString C3DMeshFileClothChunk::GetChunkDescription() const {
    return CCharString("Cloth", -1);
}