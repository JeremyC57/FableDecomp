// CClass_00ac4070::__EH_epilog3(long) -- stores the argument into the member at +0
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AC4070, oracle length 9 bytes.
// Grade: candidate -- generated for a repeated body shape and graded in the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); the batch README records the lane verdict.
//
// Retail bytes:  mov eax, dword ptr [esp + 4] ; mov dword ptr [ecx], eax ; ret 4
// Tiny-body shape `SetFirst` synthesised from the instruction pattern (the class comes from the
// manifest label when it is a plain class name, else the method is landed under a descriptive
// placeholder); member names are descriptive. 
// Leaf: ?SetBoneIndex@C3DGroup2@@QAEXJ@Z
// Header port (HP7, 2026-11-29; item 2, gen_port.py): the row's local model `CClass_00ac4070` replaced by the shared header
//   engine/C3DGroup2.h (declaration line 20, opt-in FABLE_RETAIL_C3DGROUP2); defined on the real class in
//   the Ego_r.pdb / FableWin.pdb spelling. Was ?__EH_epilog3@CClass_00ac4070@@QAEXJ@Z. Fields by offset: m_value -> BoneIndex.
#define FABLE_RETAIL_C3DGROUP2
#include "engine/C3DGroup2.h"

void C3DGroup2::SetBoneIndex(long value)
{
    BoneIndex = value;
}