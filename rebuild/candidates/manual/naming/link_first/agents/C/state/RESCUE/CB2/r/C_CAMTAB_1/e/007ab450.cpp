// Leaf: ??0CScriptModuleCameraOnAStick@NCameraModes@@QAE@PAVCThing@@ABVC3DVector@@1@Z
// NCameraModes::CScriptModuleCameraOnAStick::CScriptModuleCameraOnAStick(T* target, const C3DVector&, const C3DVector&) -- CScriptModuleBase(), vtable, a pointer and two vectors
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007AB450, oracle length 67 bytes.
// Callees: CScriptModuleBase::CScriptModuleBase @ 0x005ED070. Vtable 0x0126CF04 = NCameraModes::CScriptModuleCameraOnAStick
// (rtti-vtables.tsv); the manifest label "C3DPositionInterpolator::C3DPositionInterpolator" is propagated and rejected.
//
// Retail bytes:  push esi ; mov esi,ecx ; call CScriptModuleBase::CScriptModuleBase ; mov eax,[esp+8] ; mov [esi+4Ch],eax ;
//                mov eax,[esp+0Ch] ; mov [esi],offset vftable ; (three dword moves into +50h..+58h) ; mov eax,[esp+10h] ;
//                (three dword moves into +5Ch..+64h) ; mov eax,esi ; pop esi ; ret 0Ch
// Shape: CScriptModuleBase is 0x4C bytes (vtable + state); the first argument is stored raw at +0x4C
// before the vtable store (the compiler hoists the pointer store next to the argument load), then the
// two C3DVector members at +0x50 and +0x5C are copied as three dword moves each. No PDB layout for the
// camera module classes; member names are descriptive.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NCAMERAMODES_CSCRIPTMODULE_CONSTRUCTORS
#include "engine/NCameraModes_CScriptModuleCameraOnAStick.h"

NCameraModes::CScriptModuleCameraOnAStick::CScriptModuleCameraOnAStick(CThing* thing, const C3DVector& local_rel, const C3DVector& rel_vector)
    : Thing(thing), LocalRel(local_rel), RelVector(rel_vector)
{
}
