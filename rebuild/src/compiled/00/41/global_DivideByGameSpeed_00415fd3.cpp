// CMainGameComponent::ConvertWFToSeconds(float wf) -- world frames to seconds: wf / ConstantFPS
// Leaf: ?ConvertWFToSeconds@CMainGameComponent@@SIMM@Z
// Respell (agent BEH28, 2026-12-06; BEH27 NAME_FIXES 3): was the made-up free ?DivideByGameSpeed@@YGMM@Z (catalog _global DivideByGameSpeed, in no
//   PDB set). Ego_r.pdb 0x00415179 + FableWin.pdb 0x018A6649 ?ConvertWFToSeconds@CMainGameComponent@@SIMM@Z: a public static __fastcall taking one
//   float, which VC7.1 passes on the stack (hence `ret 4` with ecx never read). Both PDBs place it right after ?ConvertSecondsToWF@CMainGameComponent@@SIJM@Z
//   (Ego_r 0x00415167, FableWin 0x018A662F), as retail places 0x00415FD3 right after the landed ConvertSecondsToWF 0x00415FC1 (`fild [ConstantFPS] ;
//   fmul [esp+4]`); this body is the inverse (`fild [ConstantFPS] ; fdivr [esp+4]`).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00415FD3, length 13 bytes, `ret 4`.
// Data: ?ConstantFPS@CMainGameComponent@@1JA 0x01375550 (protected static long), read through the inline GetConstantFPS().
// Port: the local CMainGameComponent model replaced by engine/CMainGameComponent.h (add-only opt-in _CONVERTWFTOSECONDS declares the static).
// Size mode: 0x00415FD3 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_CMAINGAMECOMPONENT_CONVERTWFTOSECONDS
#include "engine/CMainGameComponent.h"

float FABLE_FASTCALL CMainGameComponent::ConvertWFToSeconds(float wf)
{
    return wf / GetConstantFPS();
}
