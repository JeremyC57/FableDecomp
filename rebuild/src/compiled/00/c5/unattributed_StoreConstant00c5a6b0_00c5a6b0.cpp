// CSalSwBaseVoice::StartRunOut(CREFTIME rtTime) -- slot 27 of the GameCODA software voice vtables: the base voice has no run-out, it
//   clears m_nRunOutFrames (the 3D voice overrides the slot)
// Leaf: ?StartRunOut@CSalSwBaseVoice@@MAEX_J@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C5A6B0, 13 bytes: `mov dword ptr [ecx+0D4h],0 ; ret 8`.
// Name: GameCODA SDK 2.10 symbol (CODAApi.lib Release SalSwBaseVoice.obj defines ?StartRunOut@CSalSwBaseVoice@@MAEX_J@Z, protected
//   virtual, the last slot of the class). One source: descriptive_names basis one-source:gamecoda-sdk. Body comparison (NFB23
//   evidence/SDKCMP.txt): the SDK COMDAT has the same 13 bytes except the member displacement (SDK +0xCC, native +0xD4).
//   Was the generated placeholder ?StoreConstant_00c5a6b0@CClass_00c5a6b0@@QAEXJJ@Z (NFB23 run swleaf, SalSw wave step 04).
// Identity: slot 27 (+0x6C) of the software voice vtables 0x012B5C60 / 0x012B5CD0 / 0x012B5D70 (data references only); no code
//   reference, no binding as a target.
// Model: `this` is engine/CSalSwBaseVoice.h; m_nRunOutFrames +0xD4.
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#include "engine/CSalSwBaseVoice.h"

void CSalSwBaseVoice::StartRunOut(CREFTIME rtTime)
{
    m_nRunOutFrames = 0;
}
