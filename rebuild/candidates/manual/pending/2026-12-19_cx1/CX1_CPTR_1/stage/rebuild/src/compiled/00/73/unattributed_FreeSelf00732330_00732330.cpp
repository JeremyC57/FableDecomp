// CCountedPointer<CTCSpotLight::CSpotLightInfo>::DeleteData(void* data) -- the counted pointer's per-type deleter: `delete (T*)data` (the light info has no destructor to run)
// Leaf: ?DeleteData@?$CCountedPointer@VCSpotLightInfo@CTCSpotLight@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00732330, 8 bytes, a static __fastcall member (data in ecx): `push ecx ; call operator delete 0x00BFE9BC ;
//   pop ecx ; ret`. Only its address is used: CCountedPointer<CTCSpotLight::CSpotLightInfo>::Reset 0x007323D0 stores it as the count block's DeleteFunc.
// Names (CX1, link-first binder of 0x007323D0; was a free-standing `FreeSelf` stand-in): FableWin.pdb
//   ?DeleteData@?$CCountedPointer@VCSpotLightInfo@CTCSpotLight@@@@SIXPAX@Z (one PDB), the spelling the Reset 0x007323D0 binds (same kit).
// Shape: engine/CCountedPointer.h DeleteData, explicit instantiation over the shared engine/CTCSpotLight.h nested class (class key opt-in, as the Reset row).
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CSPOTLIGHTDEF
#define FABLE_RETAIL_CTCSPOTLIGHT_BASES
#include "engine/CThing.h"
#define FABLE_RETAIL_CTCSPOTLIGHT_SPOTLIGHTINFO_CLASS_KEY
#include "engine/CTCSpotLight.h"
template void FABLE_FASTCALL CCountedPointer<CTCSpotLight::CSpotLightInfo>::DeleteData(void*);
