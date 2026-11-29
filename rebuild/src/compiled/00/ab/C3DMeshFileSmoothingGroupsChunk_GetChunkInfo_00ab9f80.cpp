// Faithful VC7.1 reconstruction of
// C3DMeshFileSmoothingGroupsChunk::GetChunkInfo (retail 0x00ab9f80)
//
// Retail disasm:
//   push esi
//   mov  esi, [esp+8]        ; esi = hidden return-buffer ptr
//   push -1                  ; len = -1
//   push 0x122d70e           ; const char* literal
//   mov  ecx, esi            ; this = return buffer
//   call CCharString::CCharString(const char*, long)  (0x99ebf0)
//   mov  eax, esi            ; return the buffer ptr
//   pop  esi
//   ret  4
//
// => returns CCharString("<chunk-name>", -1) by value.
// Naming (NF491 sr491): self ?GetChunkInfo@C3DMeshFileSmoothingGroupsChunk@@UBE?AVCCharString@@XZ -> ?GetChunkInfo@C3DMeshFileSmoothingGroupsChunk@@UBE?BVCCharString@@XZ (cv_add ret; SELF_EDIT_CLASSES signature_unique: the one PDB overload)

class CCharString
{
public:
    // (const char*, long) ctor at 0x99ebf0
    CCharString(const char* str, long len);
private:
    char* m_pData;
};

class C3DMeshFileSmoothingGroupsChunk
{
public:
    virtual const CCharString GetChunkInfo() const;
};

const CCharString C3DMeshFileSmoothingGroupsChunk::GetChunkInfo() const
{
    return CCharString("", -1);
}