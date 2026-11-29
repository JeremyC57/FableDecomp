// C3DMeshFileXTextureIndexChunk::GetChunkDescription (const, virtual)
// retail 0x00aa7010: returns CCharString built from a fixed string literal.
// Naming (NF491 sr491): self ?GetChunkDescription@C3DMeshFileXTextureIndexChunk@@UBE?AVCCharString@@XZ -> ?GetChunkDescription@C3DMeshFileXTextureIndexChunk@@UBE?BVCCharString@@XZ (cv_add ret; SELF_EDIT_CLASSES signature_unique: the one PDB overload)

class CCharString {
public:
    char* m_data;
    CCharString(const char* s, long n);
};

// The real engine ctor lives at 0x0099ebf0 (CCharString::CCharString(char const*, long)).
// Model it as an out-of-line ctor so VC7.1 emits push n; push str; mov ecx,this; call ctor.

class C3DMeshFileXTextureIndexChunk {
public:
    virtual const CCharString GetChunkDescription() const;
};

const CCharString C3DMeshFileXTextureIndexChunk::GetChunkDescription() const
{
    return CCharString("Texture Index", -1);
}