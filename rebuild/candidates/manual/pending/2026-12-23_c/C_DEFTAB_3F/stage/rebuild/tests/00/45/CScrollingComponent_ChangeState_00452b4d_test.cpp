// behaviour test for 0x00452B4D: links the row and checks CPersistContext::Transfer<CCombatAbilityData>: the check with the empty text comes first, then the default
// value is built with the interface type 0; mode 2 calls the value's own TransferBinaryIn with the load stream and the value, mode 3 its TransferBinaryOut with the
// save stream and the value, and any other mode calls neither
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CCOMBATABILITYDATA
#include "fable_string.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistContext.h"
#include "engine/CCombatAbilityData.h"
#include <cstdio>

static int g_step = 0, g_check = 0, g_ctor = 0, g_in = 0, g_out = 0;
static const void* g_stream = 0;
static const void* g_value = 0;
static const void* g_self = 0;

void CPersistContext::CheckCRC(const char* text) { if (text && *text == 0) g_check = ++g_step; }
CCombatAbilityData::CCombatAbilityData(ECombatAbilityInterfaceType type) { if (type == COMBAT_ABILITY_INTERFACE_NULL) g_ctor = ++g_step; }
void CCombatAbilityData::TransferBinaryIn(CMemoryDataInputStream& s, CCombatAbilityData& v) { ++g_in; g_self = this; g_stream = &s; g_value = &v; }
void CCombatAbilityData::TransferBinaryOut(CDataOutputStream& s, const CCombatAbilityData& v) const { ++g_out; g_self = this; g_stream = &s; g_value = &v; }

int main()
{
    unsigned long words[64];
    int i, bad = 0;
    for (i = 0; i < 64; ++i) words[i] = 0;
    CPersistContext& context = *(CPersistContext*)(void*)words;
    words[0x24 / 4] = 0x1110;                                    // PLoadStream
    words[0x28 / 4] = 0x2220;                                    // PSaveStream
    CCombatAbilityData* value = new CCombatAbilityData((ECombatAbilityInterfaceType)1);
    for (int mode = 0; mode < 6; ++mode) {
        g_step = g_check = g_ctor = g_in = g_out = 0; g_self = g_stream = g_value = 0;
        words[0x18 / 4] = mode;
        context.Transfer<CCombatAbilityData>(*value);
        if (g_check != 1 || g_ctor != 2) bad = 1;
        if (g_in != (mode == 2) || g_out != (mode == 3)) bad = 2;
        if ((mode == 2 || mode == 3) && (g_self != value || g_value != value || g_stream != (const void*)(mode == 2 ? 0x1110 : 0x2220))) bad = 3;
    }
    std::printf(bad ? "CScrollingComponent_00452b4d_TEST FAIL %d\n" : "CScrollingComponent_00452b4d_TEST PASS\n", bad);
    return bad;
}
