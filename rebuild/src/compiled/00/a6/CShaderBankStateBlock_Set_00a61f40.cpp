// CShaderBankStateBlock::Set(const CBankStateBlock*)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A61F40, oracle length 19 bytes.
// Grade: landed -- byte-exact (MATCH/RELOCATION_MATCH) and behaviour PASS under the Linux lane
//        (Wine + DDK 13.10.4035 cl.exe, 2026-10-13); the lander's winning pragma, if any, heads the file.
//
// Retail bytes:  mov eax,[esp+4] ; mov dl,[eax+8] ; mov [ecx+8],dl ; mov eax,[eax+4] ; mov [ecx+4],eax ; ret 4
// PDB CShaderBankStateBlock (12 bytes): +0x04 CStateBlock State. CStateBlock is a dword value
// (+0x04) plus a byte flag (+0x08). Copies the source block's state over this one's; the byte is
// copied before the dword, matching the retail store order.

struct CStateBlock {
    long          Value;      // +0x00 (state block id / render-state value)
    unsigned char Flag;       // +0x04 (valid / captured flag)
};

class CBankStateBlock { public:
    void*       __vftable;    // +0x00
    CStateBlock State;        // +0x04
};

struct CShaderBankStateBlock {
    CStateBlock State;        // +0x04 (PDB), after the vfptr
protected:
    virtual void Set(const CBankStateBlock* source);   // slot 3 of ??_7CShaderBankStateBlock@@6B@
};

void CShaderBankStateBlock::Set(const CBankStateBlock* source)
{
    this->State.Flag  = source->State.Flag;
    this->State.Value = source->State.Value;
}
// Naming (NF493, 2026-11-29): self -> ?Set@CShaderBankStateBlock@@MAEXPBVCBankStateBlock@@@Z (protected virtual, both PDB sets; RTTI vftable 0x0129D630 slot 3 = this row). The unused +0 vftable pointer field became the vfptr (R484-1 / R484-4); State stays at +0x04.
