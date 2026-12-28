// Behaviour test for 0x004F9A90, CTavernGameCardBaseDef::Transfer, linked with the row's object: which function of the context is called for which offset, in this order, each on the
// context that was given.
// The headers with the switches of the row.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTAVERNGAMECARDBASEDEF
#define FABLE_RETAIL_CTAVERNGAMECARDBASEDEF_HIGHLIGHT_COLOUR_PUBLIC_PASS24
#define FABLE_RETAIL_CTAVERNGAMECARDBASEDEF_HIGHLIGHT_COLOUR_BAD
#define FABLE_RETAIL_CTAVERNGAMECARDBASEDEF_PACKOFFSET
#define FABLE_RETAIL_CTAVERNGAMECARDBASEDEF_CARDORDERS
#define FABLE_RETAIL_CTAVERNGAMECARDBASEDEF_CARDPACK
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CPERSISTCONTEXT
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C2DVector.h"
#include "engine/CCardPositionsDef.h"
#include "engine/CCardDef.h"
#include "engine/CTavernGameCardBaseDef.h"
#include "engine/CPersistContext.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

// Every call the function makes is written down as text and compared with what is wanted.
static char g_log[2048];
static void Note(const char* text, ...)
{
    size_t used = strlen(g_log); if (used > sizeof g_log - 80) return;
    va_list list; va_start(list, text); _vsnprintf(g_log + used, sizeof g_log - used - 1, text, list); va_end(list);
}

static unsigned long g_def[37], g_keep[37];
static char g_context;
static void Told(const char* what, const void* context, const void* field) { Note("%s %x; ", context == &g_context ? what : "wrong context", (int)((const char*)field - (const char*)g_def)); }
template<> void CPersistContext::Transfer<ETavernGameControlType>(ETavernGameControlType& field) { Told("ETavernGameControlType", this, &field); }
template<> void CPersistContext::Transfer<float>(float& field) { Told("float", this, &field); }
template<> void CPersistContext::Transfer<long>(long& field) { Told("long", this, &field); }
template<> void CPersistContext::Transfer<CRGBColour>(CRGBColour& field) { Told("CRGBColour", this, &field); }
template<> void CPersistContext::Transfer<C2DVector>(C2DVector& field) { Told("C2DVector", this, &field); }
template<> void CPersistContext::TransferVectorOfSubComponents<CCardPositionsDef>(std::vector<CCardPositionsDef,std::allocator<CCardPositionsDef> >& field) { Told("CCardPositionsDef", this, &field); }
template<> void CPersistContext::TransferVectorOfSubComponents<CCardDef>(std::vector<CCardDef,std::allocator<CCardDef> >& field) { Told("CCardDef", this, &field); }
extern "C" void __fastcall Run(void* self, int, void* context);
#pragma comment(linker, "/alternatename:@Run@12=?Transfer@CTavernGameCardBaseDef@@UAEXAAVCPersistContext@@@Z")

int main()
{
    static const char want[] =
        "ETavernGameControlType 28; "   // ControlType
        "float 2c; "   // CardWidth
        "float 30; "   // CardHeight
        "float 34; "   // ImpulseScaleXbox
        "float 38; "   // ImpulseScalePC
        "long 3c; "   // PointerModel
        "float 40; "   // MoveSpeed
        "float 44; "   // TurnSpeed
        "float 48; "   // PointerHeightOffset
        "long 4c; "   // PointerParticleEffect
        "float 50; "   // HighlightWidth
        "CRGBColour 54; "   // HighlightColourGood
        "CRGBColour 58; "   // HighlightColourBad
        "float 5c; "   // CardSeparation
        "float 60; "   // TableSeparation
        "C2DVector 64; "   // PackOffset
        "CCardPositionsDef 6c; "   // CardOrders
        "CCardDef 78; "   // CardPack
        ;
    memset(g_def, 0x5a, sizeof g_def); memcpy(g_keep, g_def, sizeof g_def);
    Run(g_def, 0, &g_context);
    if (strcmp(g_log, want) != 0) { printf("FAIL calls: %s\n", g_log); return 1; }
    if (memcmp(g_def, g_keep, sizeof g_def) != 0) { printf("FAIL write to the definition\n"); return 1; }
    printf("004f9a90_TEST PASS\n");
    return 0;
}
