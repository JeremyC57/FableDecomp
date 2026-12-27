// Leaf: ??0CScriptModuleGoToLookAt@NCameraModes@@QAE@ABVC3DVector@@0@Z
// NCameraModes::CScriptModuleGoToLookAt::CScriptModuleGoToLookAt(const C3DVector&, const C3DVector&) -- CScriptModuleBase(), an empty CIntelligentPointer and two vectors
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007187C0, oracle length 78 bytes.
// Callees: CScriptModuleBase::CScriptModuleBase @ 0x005ED070, CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10 (landed).
// Vtables: 0x012657D8 = NCameraModes::CScriptModuleGoToLookAt, 0x01237F1C = CIntelligentPointer (rtti-vtables.tsv);
// the manifest label "C3DPositionInterpolator::C3DPositionInterpolator" is propagated and rejected.
//
// Retail bytes:  push esi ; push edi ; mov esi,ecx ; call CScriptModuleBase::CScriptModuleBase ; lea edi,[esi+4Ch] ; mov ecx,edi ;
//                mov [esi],offset CScriptModuleGoToLookAt::`vftable' ; call CBaseIntelligentPointer::CBaseIntelligentPointer ; mov eax,[esp+0Ch] ;
//                mov [edi],offset CIntelligentPointer::`vftable' ; (three dword moves into +54h..+5Ch) ; mov eax,[esp+10h] ;
//                (three dword moves into +60h..+68h) ; pop edi ; mov eax,esi ; pop esi ; ret 8
// Shape: CScriptModuleBase is 0x4C bytes. The member at +0x4C is a CIntelligentPointer<T> (8 bytes:
// vtable + pointee) whose inline constructor runs the CBaseIntelligentPointer constructor and then
// stores its own vtable -- which is why the derived vtable store is scheduled before that call and the
// CIntelligentPointer vtable store after it. The two C3DVector members at +0x54 and +0x60 are copied
// as three dword moves each. Members and layout: Ego_r.pdb (PThing, GoTo, LookAt).
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NCAMERAMODES_CSCRIPTMODULE_CONSTRUCTORS
#include "engine/NCameraModes_CScriptModuleGoToLookAt.h"

namespace {
// Scaffolding, not retail: Fable.exe has the constructor of the class body out of line here; this call, with inlining off, makes the compiler emit it.
// Internal to this file; never called.
#pragma inline_depth(0)
void* ReferenceConstructor(const C3DVector& a0, const C3DVector& a1) { return new NCameraModes::CScriptModuleGoToLookAt(a0, a1); }   // Fidelity: scaffolding, not retail; unused: a call of the constructor, so that the compiler writes its copy
#pragma inline_depth()
}
