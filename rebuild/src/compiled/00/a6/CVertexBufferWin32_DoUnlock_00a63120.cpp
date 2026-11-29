// CVertexBufferWin32::DoUnlock() (private virtual, vftable slot 2) -- calls slot 12 of the COM-style (`__stdcall`) interface held at +0x4
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A63120, oracle length 10 bytes.
// Grade: candidate -- generated for a repeated body shape and graded in the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); the batch README records the lane verdict.
//
// Retail bytes:  mov eax, dword ptr [ecx + 4] ; mov ecx, dword ptr [eax] ; push eax ; call dword ptr [ecx + 0x30] ; ret 
// Tiny-body shape `CallInterfaceSlot` synthesised from the instruction pattern (the class comes from the
// manifest label when it is a plain class name, else the method is landed under a descriptive
// placeholder); member names are descriptive. 
struct IInterface {                       // COM-style: `this` is pushed as the first stack argument
    virtual long __stdcall Slot0();
    virtual long __stdcall Slot1();
    virtual long __stdcall Slot2();
    virtual long __stdcall Slot3();
    virtual long __stdcall Slot4();
    virtual long __stdcall Slot5();
    virtual long __stdcall Slot6();
    virtual long __stdcall Slot7();
    virtual long __stdcall Slot8();
    virtual long __stdcall Slot9();
    virtual long __stdcall Slot10();
    virtual long __stdcall Slot11();
    virtual long __stdcall Method();       // slot 12
};

class CVertexBufferWin32 { public:
    // +0x0 the vfptr (was an unused 4-byte pad; R488-2)
    IInterface* m_pInterface;              // +0x4
private:
    virtual void DoUnlock();               // slot 2 of ??_7CVertexBufferWin32@@6B@ (0x0129BA20)
};

void CVertexBufferWin32::DoUnlock()
{
    m_pInterface->Method();
}
// Naming (NF494, 2026-11-29): self ?DoUnlock@CVertexBufferWin32@@QAEXXZ -> ?DoUnlock@CVertexBufferWin32@@EAEXXZ (private virtual, both PDB sets; RTTI vftable 0x0129BA20 slot 2; slot 12 of IDirect3DVertexBuffer9 is Unlock). The unused +0 pad became the vfptr (R488-2: m_pInterface stays +0x4, sizeof 8).
