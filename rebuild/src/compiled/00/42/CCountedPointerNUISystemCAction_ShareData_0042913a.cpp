#pragma optimize("s", on)
// CCountedPointer<CTexture>::ShareData(CTexture* data, CCPPointerInfo* info) -- adopt another pointer's count block: if it differs, release ours (ReleaseData 0x0041BB30), take Data / Info and bump the count
// Leaf: ?ShareData@?$CCountedPointer@VCTexture@@@@QAEXPAVCTexture@@PAVCCPPointerInfo@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0042913A, 38 bytes, thiscall `ret 8`. Callee: 0x0041BB30.
// Identity (agent DEF71, 2026-12-09, run ctex; F-DEF70-13): T is CTexture from two sources: (1) the callee 0x0041BB30 is bound
//   ?ReleaseData@?$CCountedPointer@VCTexture@@@@QAEXXZ and the only retail caller, 0x00429A62 (call site 0x00429A6E), is the landed
//   ??4?$CCountedPointer@VCTexture@@@@ row, which binds this spelling here (reloc_bindings, witness 00429a62); (2) FableWin.pdb has
//   ?ShareData@?$CCountedPointer@VCTexture@@@@QAEXPAVCTexture@@PAVCCPPointerInfo@@@Z (0x01B1F606; one PDB: Ego_r.pdb and Ego_d do not keep it).
//   The catalog label CCountedPointer<NUISystem::CAction>::ShareData was a propagated family label (ReleaseData<CAction> is 0x00429160, not this callee).
// Was ?ShareData@CCPtr@@QAEXPAXPAJ@Z (local CCPtr stand-in, ReleaseCur_0041bb30); ported onto engine/CCountedPointer.h in the form of the landed
//   sibling 0x004190E2 (FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY: the callee is out of line in this size TU). Bytes unchanged.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#include "engine/CCountedPointer.h"
class CTexture;
template void CCountedPointer<CTexture>::ShareData(CTexture*, CCPPointerInfo*);
