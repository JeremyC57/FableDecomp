// Behaviour test for CTCBuyableHouse::IncrementDressLevel @ 0x006C04B0 (wfr3 C05: the row moved onto engine/CTCBuyableHouse.h).
// The retail class is polymorphic and its members are private, so the test drives a raw 0x4C-byte buffer through the member and
// reads CurrentDressLevel (+0x1C) / FrameToNextCheckIfWeNeedToCreateAnything (+0x34) by offset; SetupDressingAtLevel and
// CWorld::GetFrame are stubbed here.
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBUYABLEHOUSE
#define FABLE_RETAIL_CTCBUYABLEHOUSE_FRAMEUPDATE
#define FABLE_RETAIL_CTCBUYABLEHOUSE_RECEIVEDCONFIRMATION
#include "engine/ETCInterfaceType.h"
#include "engine/CTCBuyableHouse.h"
#include "engine/CWorld.h"
#include <stdio.h>
#include <string.h>

static long g_lastLvl = -999;
static void* g_lastThis = 0;
void CTCBuyableHouse::SetupDressingAtLevel(long level) { g_lastLvl = level; g_lastThis = this; }
long __fastcall CWorld::GetFrame() { return 0x1234; }

int main()
{
    static unsigned long buf[0x4c / 4];
    memset(buf, 0, sizeof(buf));
    buf[0x1c / 4] = 41;
    CTCBuyableHouse* h = reinterpret_cast<CTCBuyableHouse*>(buf);
    h->IncrementDressLevel();
    if (g_lastLvl == 42 && g_lastThis == buf && buf[0x34 / 4] == 0x1234)
        printf("OK_006c04b0\n");
    else
        printf("FAIL lvl=%ld f34=%lx\n", g_lastLvl, buf[0x34 / 4]);
    return 0;
}
