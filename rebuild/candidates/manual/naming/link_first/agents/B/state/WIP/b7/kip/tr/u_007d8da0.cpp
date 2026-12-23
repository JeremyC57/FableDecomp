// CTCTavernGameSpotTheAddition::`scalar deleting destructor'(unsigned int) -- ~CTCTavernGameSpotTheAddition 0x007D9EF0, then operator delete when bit 0 of the flags is set
// Leaf: ??0CTCTavernGameSpotTheAddition@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007D9ED0, thiscall, `ret 4`; speed TU
// Identity: slot 0 of vtable 0x0126F814 (RTTI .?AVCTCTavernGameSpotTheAddition@@). Form of the landed 0x00456851.
#include <stddef.h>   // wchar_t = unsigned short under VC7.1 without /Zc:wchar_t
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCTAVERNGAME
#define FABLE_RETAIL_CTCTAVERNGAME_GETDEF_OUTOFLINE
#define FABLE_RETAIL_CTAVERNGAMEDEF_PRIZESCORES_VECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/fable_script_text.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CTavernGameDef.h"
#include "engine/CTCTavernGameSpotTheAddition.h"

CTCTavernGameSpotTheAddition::CTCTavernGameSpotTheAddition(CThing& owner)
    : CTCTavernGame(owner)
{
    CDefPointer<const CTavernGameDef> def;
    GetDef(&def);
    TargetTime = (def->PrizeScores.end() - 1)->Score;
    PointerScale = 0.0f;
    Pointer = 0;
}
