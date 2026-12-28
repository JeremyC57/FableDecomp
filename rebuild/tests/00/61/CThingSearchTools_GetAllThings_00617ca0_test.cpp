// Behaviour test for 0x00617CA0, CThingSearchTools::GetAllThings<CThing, list<const CThing*>, CThingFilter_HasTC>, linked with the row's object:
// every thing that the scans include (IncludeInThingScans and Activated set, Dead and InLimbo clear) and that the filter accepts gets a node of 12 bytes at the end of the
// result, in the order of the class list. The filter is not asked for the others.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// malloc is the test's own, so the number and the size of the nodes are seen; each block has guard words behind it.
static int g_mallocs = 0, g_otherSize = 0; static unsigned long g_blocks[24][8]; static bool g_watch = false;
extern "C" void* __cdecl malloc(size_t size)
{
    if (!g_watch) { static double heap[0x8000]; static size_t used = 0; void* at = heap + used; used += (size + 7) / 8; return used <= 0x8000 ? at : 0; }
    if (size != 12) ++g_otherSize;
    if (g_mallocs == 24) return 0;
    unsigned long* block = g_blocks[g_mallocs++]; for (int i = 0; i < 8; ++i) block[i] = 0xD0D0D0D0; return block;
}
extern "C" void __cdecl free(void*) { }

struct SNode { SNode* next; SNode* prev; void* value; };                             // STLport list node
struct SThing { unsigned char bytes[0x98]; };                                        // UsingComponents +0x20, Components +0x44, the state byte +0x91
enum { COUNT = 20 };
static SThing g_things[COUNT], g_before[COUNT];
static SNode g_head, g_nodes[COUNT];
static SNode* g_list = &g_head;                                                      // the list object: a pointer to its header node
static int g_faults = 0, g_asked = 0, g_listed = 0;
static int g_askedThings[COUNT];
static char g_tools[4], g_filter[4];

extern "C" void* __fastcall ClassList(void* self) { if (self != g_tools) ++g_faults; ++g_listed; return &g_list; }   // CThingSearchTools::PeekClassList
#pragma comment(linker, "/alternatename:?PeekClassList@CThingSearchTools@@IBEABV?$list@PAVCClass@@V?$allocator@PAVCClass@@@std@@@std@@XZ=@ClassList@4")
extern "C" bool __fastcall Filter(const void* self, int, const SThing* thing)          // CThingFilter_HasTC::operator(): accepts what Accept has marked
{
    int i = (int)(thing - g_things); if (self != g_filter || i < 0 || i >= COUNT || thing != g_things + i) { ++g_faults; return false; }
    if (g_asked < COUNT) g_askedThings[g_asked] = i; ++g_asked; return thing->bytes[0] != 0;
}
#pragma comment(linker, "/alternatename:??RCThingFilter_HasTC@@QBE_NABVCThing@@@Z=@Filter@12")
static void Accept(int i, bool yes) { g_things[i].bytes[0] = yes; }

extern "C" void __cdecl NotReached() { printf("FAIL a function of another row is called\n"); exit(1); }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=_NotReached")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=_NotReached")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?Compare@?$CBasicString@D@@KIJPBD0@Z=_NotReached")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?erase@?$vector@U?$pair@VC3DVector@@VCCharString@@@std@@V?$allocator@U?$pair@VC3DVector@@VCCharString@@@std@@@2@@std@@QAEPAU?$pair@VC3DVector@@VCCharString@@@2@PAU32@0@Z=_NotReached")
#pragma comment(linker, "/alternatename:?GetRegionEntranceDisplayName@CTCActionUseScriptedHook@@QBEABVCCharString@@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?GetRegionEntranceName@CTCActionUseScriptedHook@@QBEABVCCharString@@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?push_back@?$vector@U?$pair@VC3DVector@@VCCharString@@@std@@V?$allocator@U?$pair@VC3DVector@@VCCharString@@@std@@@2@@std@@QAEXABU?$pair@VC3DVector@@VCCharString@@@2@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?GetDisplayName@CTCDRegionExit@@QBEABVCCharString@@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?GetMiniMapRegionExitTextOffset@CRegion@@QBE_NABVCCharString@@AAVC2DVector@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?GetRegionName@CTCDRegionExit@@QBEABVCCharString@@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?GetRegionNumberMapIsIn@CWorldMap@@QBEJJ@Z=_NotReached")
#pragma comment(linker, "/alternatename:?GetRegionNumberFromName@CWorldMap@@QBEJABVCCharString@@@Z=_NotReached")
extern "C" void __fastcall All(void* self, int, const void* filter, SNode** result);
#pragma comment(linker, "/alternatename:@All@16=??$GetAllThings@VCThing@@V?$list@PBVCThing@@V?$allocator@PBVCThing@@@std@@@std@@VCThingFilter_HasTC@@@CThingSearchTools@@QBEXABVCThingFilter_HasTC@@AAV?$list@PBVCThing@@V?$allocator@PBVCThing@@@std@@@std@@@Z")

static int Fail(const char* what, int i) { printf("FAIL %s %d\n", what, i); return 1; }

int main()
{

    // the first sixteen things have each combination of the four state bits, the last four are included; every other bit of the byte is set in odd things
    static const unsigned char bit[4] = { 0x01, 0x04, 0x08, 0x20 };                  // Dead, IncludeInThingScans, Activated, InLimbo
    int wantAsked[COUNT], nAsked = 0, wantTaken[COUNT], nTaken = 0;
    for (int i = 0; i < COUNT; ++i)
    {
        int state = i < 16 ? i : 6; unsigned char& flags = g_things[i].bytes[0x91];
        for (int b = 0; b < 4; ++b) if (state >> b & 1) flags |= bit[b];
        if (i & 1) flags |= 0xD2;
        g_nodes[i].value = &g_things[i]; g_nodes[i].next = i + 1 < COUNT ? &g_nodes[i + 1] : &g_head; g_nodes[i].prev = i ? &g_nodes[i - 1] : &g_head;
        bool accepted = i != 17; Accept(i, accepted);
        if (state == 6) { wantAsked[nAsked++] = i; if (accepted) wantTaken[nTaken++] = i; }
    }
    g_head.next = &g_nodes[0]; g_head.prev = &g_nodes[COUNT - 1]; g_head.value = 0;
    memcpy(g_before, g_things, sizeof g_things);
    SNode header, old; void* const oldValue = &old; SNode* result = &header;          // the result holds one node already
    header.next = header.prev = &old; header.value = g_filter; old.next = old.prev = &header; old.value = oldValue;

    g_watch = true;
    All(g_tools, 0, g_filter, &result);
    g_watch = false;

    if (g_faults) return Fail("a call with other arguments", g_faults);
    if (g_mallocs != nTaken || g_otherSize) return Fail("nodes of 12 bytes", g_mallocs);
    for (int m = 0; m < g_mallocs; ++m) for (int w = 3; w < 8; ++w) if (g_blocks[m][w] != 0xD0D0D0D0) return Fail("write behind a node", m);
    if (g_listed != 1) return Fail("calls of PeekClassList", g_listed);
    if (g_asked != nAsked) return Fail("things that the filter is asked for", g_asked);
    for (int k = 0; k < nAsked; ++k) if (g_askedThings[k] != wantAsked[k]) return Fail("order of the filter's things", k);
    if (result != &header || header.value != g_filter || header.next != &old || old.prev != &header || old.value != oldValue) return Fail("the header or the old node", 0);
    SNode* at = &old;
    for (int k = 0; k < nTaken; ++k)
    {
        SNode* node = at->next;
        if (node != (SNode*)g_blocks[k] || node->prev != at || node->value != &g_things[wantTaken[k]]) return Fail("node", k);
        at = node;
    }
    if (at->next != &header || header.prev != at) return Fail("the end of the result", nTaken);
    if (memcmp(g_before, g_things, sizeof g_things) != 0) return Fail("write to a thing", 0);
    for (int k = 0; k < COUNT; ++k) if (g_nodes[k].value != &g_things[k] || g_nodes[k].next != (k + 1 < COUNT ? &g_nodes[k + 1] : &g_head) || g_nodes[k].prev != (k ? &g_nodes[k - 1] : &g_head)) return Fail("write to the class list", k);

    g_head.next = g_head.prev = &g_head; g_asked = 0;                                 // an empty class list
    All(g_tools, 0, g_filter, &result);
    if (g_asked || at->next != &header || header.prev != at) return Fail("an empty class list", 0);
    printf("00617ca0_TEST PASS\n");
    return 0;
}
