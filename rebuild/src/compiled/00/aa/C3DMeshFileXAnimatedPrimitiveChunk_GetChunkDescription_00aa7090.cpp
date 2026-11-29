// Byte-exact reconstruction of
// C3DMeshFileXAnimatedPrimitiveChunk::GetChunkDescription  @ 0x00aa7090
//
// Retail:
//   push esi
//   mov  esi, [esp+8]          ; hidden return-buffer ptr
//   push -1
//   push 0x129e2a4             ; const char* literal
//   mov  ecx, esi
//   call 0x99ebf0             ; CCharString::CCharString(const char*, long)
//   mov  eax, esi
//   pop  esi
//   ret  4
//
// It is a const virtual returning CCharString by value; the body just
// constructs a CCharString from a fixed string literal address with len -1.
// Naming (NF491 sr491): self ?GetChunkDescription@C3DMeshFileXAnimatedPrimitiveChunk@@UBE?AVCCharString@@XZ -> ?GetChunkDescription@C3DMeshFileXAnimatedPrimitiveChunk@@UBE?BVCCharString@@XZ (cv_add ret; SELF_EDIT_CLASSES signature_unique: the one PDB overload)

class CCharString
{
public:
    // ctor at 0x99ebf0 : (const char* str, long len)
    CCharString(const char* str, long len);
private:
    char* m_ptr;
};

class C3DMeshFileXAnimatedPrimitiveChunk
{
public:
    virtual const CCharString GetChunkDescription() const;
    // pad so the slot doesn't matter for byte parity of the body itself
};

const CCharString C3DMeshFileXAnimatedPrimitiveChunk::GetChunkDescription() const
{
    return CCharString("Animated Primitive", -1);
}