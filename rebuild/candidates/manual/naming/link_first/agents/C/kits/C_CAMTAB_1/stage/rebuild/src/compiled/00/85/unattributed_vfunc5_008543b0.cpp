// NCameraModes::CScriptModuleSpline::GetModuleFOV(float&) const -- stores CurrentSplineFOV (+0x50) in the argument and returns true
// Leaf: ?GetModuleFOV@CScriptModuleSpline@NCameraModes@@UBE_NAAM@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008543B0, oracle length 14 bytes.
// Grade: candidate -- generated for a repeated body shape and graded in the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); the batch README records the lane verdict.
//
// Retail bytes:  mov eax, dword ptr [ecx + 0x50] ; mov ecx, dword ptr [esp + 4] ; mov dword ptr [ecx], eax ; mov al, 1 ; ret 4
// Tiny-body shape `GetOut`: one member stored through the reference. Class, function and member names:
// Ego_r.pdb; the function is slot 5 of the class table 0x01275A6C (RTTI
// .?AVCScriptModuleSpline@NCameraModes@@).
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NCAMERAMODES_CSCRIPTMODULESPLINE
#include "engine/NCameraModes_CScriptModuleBase.h"

bool NCameraModes::CScriptModuleSpline::GetModuleFOV(float& fov) const
{
    fov = CurrentSplineFOV;
    return true;
}
