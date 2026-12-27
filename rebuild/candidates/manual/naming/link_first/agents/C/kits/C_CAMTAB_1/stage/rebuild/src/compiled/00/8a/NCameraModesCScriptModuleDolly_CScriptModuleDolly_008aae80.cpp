// Leaf: ??0CScriptModuleDolly@NCameraModes@@QAE@ABVC3DVector@@0AAM@Z
// NCameraModes::CScriptModuleDolly::CScriptModuleDolly(const C3DVector&, const C3DVector&, float&) -- CScriptModuleBase(), vtable, two vectors and a float
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008AAE80, oracle length 69 bytes.
// Callees: CScriptModuleBase::CScriptModuleBase @ 0x005ED070. Vtable 0x01278160 = NCameraModes::CScriptModuleDolly
// (rtti-vtables.tsv); the manifest label "C3DPositionInterpolator::C3DPositionInterpolator" is propagated and rejected.
//
// Retail bytes:  push esi ; mov esi,ecx ; call CScriptModuleBase::CScriptModuleBase ; mov eax,[esp+8] ; mov [esi],offset vftable ;
//                (three dword moves into +4Ch..+54h) ; mov eax,[esp+0Ch] ; mov ecx,[eax] ; mov [esi+58h],ecx ; mov edx,[eax+4] ;
//                mov ecx,[esp+10h] ; mov [esi+5Ch],edx ; mov eax,[eax+8] ; mov [esi+60h],eax ; mov edx,[ecx] ; mov [esi+64h],edx ;
//                mov eax,esi ; pop esi ; ret 0Ch
// Shape: CScriptModuleBase is 0x4C bytes; the two C3DVector members at +0x4C and +0x58 are copied as
// three dword moves each, and the third argument is read through its pointer (`mov edx,[ecx]`), so it
// is a reference to a 4-byte value (a float) stored at +0x64. Members and layout:
// Ego_r.pdb (PosAround, DollyVector, TimeFor360Turn).
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NCAMERAMODES_CSCRIPTMODULE_CONSTRUCTORS
#include "engine/NCameraModes_CScriptModuleDolly.h"

namespace {
// Scaffolding, not retail: Fable.exe has the constructor of the class body out of line here; this call, with inlining off, makes the compiler emit it.
// Internal to this file; never called.
#pragma inline_depth(0)
void* ReferenceConstructor(const C3DVector& a0, const C3DVector& a1, float& a2) { return new NCameraModes::CScriptModuleDolly(a0, a1, a2); }   // Fidelity: scaffolding, not retail; unused: a call of the constructor, so that the compiler writes its copy
#pragma inline_depth()
}
