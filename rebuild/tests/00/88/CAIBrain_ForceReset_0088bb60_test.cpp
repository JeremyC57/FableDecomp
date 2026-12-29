// Links the row object: CAIBrain::ForceReset(): a local output for the other ForceReset; its thing pointer and its action are released behind it.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
class CBaseIntelligentPointer { public: virtual ~CBaseIntelligentPointer(); };
class CBrainOutput { public: CBrainOutput(); unsigned long words[18]; };
class CAIBrain { public: void ForceReset(); bool ForceReset(CBrainOutput& output); };
struct Block { long refs; void (__fastcall* destroy)(void* object); void* object; };
static int g_order, g_wrong, g_deleted; static Block* g_block; static CBrainOutput* g_output;
static void __fastcall DestroyAction(void* object) { g_order = g_order * 10 + 4; if (object != (void*)0x01230000) ++g_wrong; }
void operator delete(void* pointer) { if (pointer == g_block && pointer) { ++g_deleted; g_order = g_order * 10 + 5; } }
CBrainOutput::CBrainOutput() { g_order = g_order * 10 + 1; g_output = this; memset(words, 0, 17 * 4); }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { g_order = g_order * 10 + 3; if ((unsigned long*)this != g_output->words + 16) ++g_wrong; }
bool CAIBrain::ForceReset(CBrainOutput& output)
{
    g_order = g_order * 10 + 2;
    if (this != (CAIBrain*)0x07650000 || &output != g_output) ++g_wrong;
    output.words[8] = 0x01230000; output.words[9] = (unsigned long)g_block;
    return true;
}
#define CHECK(x) if (!(x)) { printf("0088bb60_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    CAIBrain* brain = (CAIBrain*)0x07650000; Block block = { 2, DestroyAction, (void*)0x01230000 };
    brain->ForceReset();                                                       // no action
    CHECK(g_order == 123 && g_wrong == 0)
    g_order = 0; g_block = &block; brain->ForceReset();                        // someone else holds the action
    CHECK(g_order == 123 && g_wrong == 0 && block.refs == 1 && g_deleted == 0)
    g_order = 0; brain->ForceReset();                                          // the last holder
    CHECK(g_order == 12345 && g_wrong == 0 && block.refs == 0 && g_deleted == 1)
    printf("0088bb60_TEST PASS\n");
    return 0;
}
