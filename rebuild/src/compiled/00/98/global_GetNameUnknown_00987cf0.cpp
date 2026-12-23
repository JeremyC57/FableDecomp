// CShaderBase::GetDebugName() const -- returns "(Unknown)" as a CCharString
// Leaf: ?GetDebugName@CShaderBase@@MBE?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00987CF0, oracle length 25 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane
//        (Wine + DDK 13.10.4035 cl.exe, 2026-10-13).
//
// Retail bytes:  push esi ; mov esi,[esp+8] ; push -1 ; push offset "(Unknown)" ; mov ecx,esi ; call CCharString::CCharString(char*,long) ; mov eax,esi ; pop esi ; ret 4
// A CCharString returned by value: the hidden result slot (first stack argument) is constructed
// from the literal with length -1 (strlen) through the landed-trusted CCharString(char*, long)
// @ 0x0099EBF0 and its address is returned in eax; `this` is unused.
// Name: slot 1 of the vftables of CShaderBase 0x0129A030, CPixelShader 0x0129A054 and CVertexShader 0x0129B3D0 (RTTI); Ego_r.pdb and FableWin.pdb
// ?GetDebugName@CShaderBase@@MBE?AVCCharString@@XZ. Was ?GetName_Unknown@global_Methods@@QAE?AVCCharString@@XZ.
#include "fable_string.h"
#include "engine/CShaderBase.h"

CCharString CShaderBase::GetDebugName() const
{
    return CCharString("(Unknown)", -1);
}