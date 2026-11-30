// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12). Member accesses x/y/z respelled to the PDB X/Y/Z.
// Name fix (agentNF6 2026-11-10): GFGetTime 0x009E1BC0 is ?GFGetTime@@YINXZ (Ego_r.pdb / FableWin.pdb: global __fastcall, double, no arguments); the (float) narrowing is free on x87 without /Op.
// CNewFrontendGameComponent::UpdateInterpolation @ retail 0x0042dbfa (98 bytes)
// Leaf: ?UpdateInterpolation@CNewFrontendGameComponent@@AAEXAAVCEngineInterpolationInfo@@@Z
// NF555 (2026-11-30; type-model port onto the engine header, NF531-2): Ego_r.pdb / FableWin.pdb
//   ?UpdateInterpolation@CNewFrontendGameComponent@@AAEXAAVCEngineInterpolationInfo@@@Z (private), as engine/CNewFrontendGameComponent.h
//   declares it; the row-local view (start time +0xb8, cached vector +0xcc) and the four-vector out record become the header's
//   m_fLastUpdateTime +0xB8 / m_LastInterp +0xCC (CEngineInterpolationInfoSet) and CEngineInterpolationInfo Current / Last /
//   PausedCurrent / PausedLast (+0x00 / +0x0C / +0x18 / +0x24); the X / Y / Z of the old C3DVector local are the set's
//   GTPredictedRenderAt / GTPredictedTimeSinceLastRenderFrame / WFInterpolate (the preamble of the landed ctor 0x0042EA8F, without
//   the set's zeroing ctor opt-in: retail stores only the two zeros). The comment block below keeps HEAD's description.
//
// Genuine C++ decompilation, real statements only. The retail routine is a
// __fastcall member (this in ecx, one stack out-param, `ret 4`). It builds a
// zeroed 3D vector whose Z is an interpolation weight, then fans that vector and
// the currently-stored vector (this->m_cc @ +0xcc) out into a 4-slot output
// buffer and finally caches the new vector back into this->m_cc.
//
// Retail idiom mapped 1:1:
//   sub esp,0xc                              -> local C3DVector v
//   fldz; fstp [ebp-0xc]                     -> v.x = 0.0f
//   fldz; fstp [ebp-0x8]                     -> v.y = 0.0f
//   mov ebx,ecx                              -> keep `this`
//   call 0x5b3fc6                            -> float t = Frontend_GetInterpTime()
//   fsub [ebx+0xb8]                          -> t -= this->m_StartTime  (+0xb8)
//   fmul ds:0x1230c38                        -> t *= g_FrontendInterpScale
//   fstp [ebp-0x4]                           -> v.z = t
//   3x movsd  out+0x00 <- v                  -> out->a = v
//   3x movsd  out+0x0c <- [ebx+0xcc]         -> out->b = this->m_cc
//   3x movsd  out+0x18 <- v                  -> out->c = v
//   3x movsd  out+0x24 <- [ebx+0xcc]         -> out->d = this->m_cc
//   3x movsd  [ebx+0xcc] <- v                -> this->m_cc = v
//   pop edi/esi/ebx; leave; ret 4
//
// The two independent `v.x = 0` / `v.y = 0` stores at the very top let VC7.1
// schedule the ebx/esi/edi callee-saves in between them (matching the retail
// interleave), and the whole-struct assignments (`out->a = v`, etc.) are what
// the compiler lowers to the 3x movsd copies. `g_FrontendInterpScale` is a plain
// global float multiplicand -> `fmul ds:0x...`.

#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#define FABLE_RETAIL_CENGINEINTERPOLATIONINFO_NESTED_SET
#define FABLE_RETAIL_CNEWFRONTENDGAMECOMPONENT_RUN
#define FABLE_RETAIL_CNEWFRONTENDGAMECOMPONENT_FILENAMES_FILETIMES
#define FABLE_RETAIL_CNEWFRONTENDGAMECOMPONENT_CTOR_DTOR
#include "engine/CGameComponent.h"
#include "engine/CStopWatch.h"
#include "engine/CEngineInterpolationInfo.h"
#include "engine/CNewFrontendGameComponent.h"
#pragma optimize("s",on)                                  // after the includes (F519-3)

// Masked externs: call rel32 / abs ds operand are relocation-masked in parity.
double __fastcall GFGetTime();                             // 0x009E1BC0 ?GFGetTime@@YINXZ
extern float g_FrontendInterpScale_0042dbfa;              // ds:0x1230c38

void CNewFrontendGameComponent::UpdateInterpolation(CEngineInterpolationInfo& info)
{
    CEngineInterpolationInfoSet set;
    set.GTPredictedRenderAt = 0.0f;
    set.GTPredictedTimeSinceLastRenderFrame = 0.0f;
    set.WFInterpolate = ((float)GFGetTime() - m_fLastUpdateTime)
          * g_FrontendInterpScale_0042dbfa;

    info.Current = set;
    info.Last = m_LastInterp;
    info.PausedCurrent = set;
    info.PausedLast = m_LastInterp;
    m_LastInterp = set;
}
