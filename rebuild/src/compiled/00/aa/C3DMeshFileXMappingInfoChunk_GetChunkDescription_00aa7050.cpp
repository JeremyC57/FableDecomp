// C3DMeshFileXMappingInfoChunk::GetChunkDescription
// Returns a CCharString by value describing the chunk.
// Naming (NF491 sr491): self ?GetChunkDescription@C3DMeshFileXMappingInfoChunk@@UBE?AVCCharString@@XZ -> ?GetChunkDescription@C3DMeshFileXMappingInfoChunk@@UBE?BVCCharString@@XZ (cv_add ret; SELF_EDIT_CLASSES signature_unique: the one PDB overload)

class CCharString {
public:
    CCharString(const char* s, long len);
    char* m_data;
    int   m_len;
};

class C3DMeshFileXMappingInfoChunk {
public:
    virtual const CCharString GetChunkDescription() const;
    void* vtbl_pad;
};

const CCharString C3DMeshFileXMappingInfoChunk::GetChunkDescription() const
{
    return CCharString("Mapping Info", -1);
}