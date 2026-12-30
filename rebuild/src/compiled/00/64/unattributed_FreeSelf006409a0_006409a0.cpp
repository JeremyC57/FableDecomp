// CCountedPointer<CTCLight::CLightInfo>::DeleteData(void* data) -- the deleter that the count block of the pointer stores
// Leaf: ?DeleteData@?$CCountedPointer@VCLightInfo@CTCLight@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006409A0, 8 bytes, `__fastcall`; operator delete alone, CLightInfo has no destructor.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CLIGHTDEF
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CTCLIGHT_DRAWLIGHT
#include "engine/CRGBColour.h"
#include "engine/CThing.h"
#include "engine/CTCLight.h"
template void FABLE_FASTCALL CCountedPointer<CTCLight::CLightInfo>::DeleteData(void*);
