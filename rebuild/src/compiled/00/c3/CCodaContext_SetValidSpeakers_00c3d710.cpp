// Leaf: ?SetValidSpeakers@CCodaContext@@AAEXW4COUTPUTCONFIG@@@Z
#define FABLE_RETAIL_CODA_OUTPUT_CONFIG
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#include "engine/CCodaContext.h"
#include "engine/CodaCaps.h"
void CCodaContext::SetValidSpeakers(COUTPUTCONFIG mode)
{
    switch (mode) {
    case C_OUTPUT_QUAD:
        g_SalCaps.nSpeakers = 4;
        g_SalCaps.ffSpeakers = 0x33;
        break;
    case C_OUTPUT_NONE:
        g_SalCaps.nSpeakers = 0;
        g_SalCaps.ffSpeakers = 0;
        break;
    case C_OUTPUT_7POINT1:
        g_SalCaps.nSpeakers = 8;
        g_SalCaps.ffSpeakers = 0xff;
        break;
    default:
        g_SalCaps.nSpeakers = 2;
        g_SalCaps.ffSpeakers = 3;
        break;
    case C_OUTPUT_5POINT1:
    case C_OUTPUT_DOLBY_DIGITAL:
    case C_OUTPUT_DTS:
        g_SalCaps.nSpeakers = 6;
        g_SalCaps.ffSpeakers = 0x3f;
        break;
    }
}
