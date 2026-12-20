// CCountedPointer<CTCSpotLight::CSpotLightInfo>::Reset(T* data) -- drop the current share (destroying the pointee on the last reference), then adopt data with a fresh count block
// Leaf: ?Reset@?$CCountedPointer@VCSpotLightInfo@CTCSpotLight@@@@QAEXPAVCSpotLightInfo@CTCSpotLight@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007323D0, 103 bytes, thiscall, `ret 4`. Stores DeleteData 0x00732330.
// Names (CX1, link-first group 2; was CCountedPointer_00732330::Reset, a stand-in with a local count-block model): Ego_r.pdb + FableWin.pdb
//   ?Reset@?$CCountedPointer@VCSpotLightInfo@CTCSpotLight@@@@QAEXPAVCSpotLightInfo@CTCSpotLight@@@Z; Ego_r CTCSpotLight::PLightInfo is that pointer.
// Shape: engine/CCountedPointer.h Reset: ReleaseData expanded (its trailing Data store is dead), Data = data, then the count block
//   for a non-null data re-reads Data through `this`; a failed new leaves Info 0. DeleteData is only declared (_DECL_ONLY; its body is the row 0x00732330).
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CSPOTLIGHTDEF
#define FABLE_RETAIL_CTCSPOTLIGHT_BASES
#include "engine/CThing.h"
#define FABLE_RETAIL_CTCSPOTLIGHT_SPOTLIGHTINFO_CLASS_KEY
#include "engine/CTCSpotLight.h"
template void CCountedPointer<CTCSpotLight::CSpotLightInfo>::Reset(CTCSpotLight::CSpotLightInfo*);
