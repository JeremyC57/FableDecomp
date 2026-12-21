// CSkeletalMorphs::CSkeletalMorphs() -- zeroes three pointer members and the flag byte at +0xd
// Leaf: ??0CSkeletalMorphs@@QAE@XZ
// Name fix (PB1, kit PB1_TOKRESP_1): self respelt by token rename from ??0CNavigationLayer@@QAE@XZ to the PDB spelling
//   ??0CSkeletalMorphs@@QAE@XZ that the landed caller 0x004E788A already binds (the binder only references it; no copy). Rename-only: the
//   object is bit-identical apart from the symbol name.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E78D4, oracle length 16 bytes.
// Grade: candidate -- generated for a repeated body shape and graded in the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); the batch README records the lane verdict.
//
// Retail bytes:  mov eax, ecx ; xor ecx, ecx ; mov dword ptr [eax], ecx ; mov dword ptr [eax + 4], ecx ; mov dword ptr [eax + 8], ecx ; mov byte ptr [eax + 0xd], cl ; ret 
// Tiny-body shape `CtorZeroThreeAndByte`: a default constructor over three dword members and one
// byte flag (the dword members are initialised in declaration order from a zeroed ecx; `this` is
// returned). The class comes from the manifest label; member names are descriptive.
struct CSkeletalMorphs {
    void* m_pFirst;                        // +0
    void* m_pSecond;                       // +4
    void* m_pThird;                        // +8
    unsigned char _pad[0x1];
    unsigned char m_flag;                  // +0xd
    CSkeletalMorphs();
};

CSkeletalMorphs::CSkeletalMorphs()
    : m_pFirst(0), m_pSecond(0), m_pThird(0), m_flag(0)
{
}