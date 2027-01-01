// Behaviour test of 0x00C19F60, run on the object of the unit: the destructor of the interface puts the table of the interface back and touches nothing else.
#define ROW "00c19f60"
#define PASS "PASS_00c19f60"
#include "../tests/00/c1/PKCDefaultFileManagerFixture.h"
extern "C" void* g_baseTable[2];      // class table 0x012B2FB8
#pragma comment(linker, "/alternatename:_g_baseTable=??_7PKCFileManager@@6B@")
static void Test()
{
    long a[3] = { 1, 2, 3 }; Dirty((PKCFileManager*)a)->PKCFileManager::~PKCFileManager();
    CHECK(a[0] == (long)g_baseTable && a[1] == 2 && a[2] == 3); ORDER("");
}
