// Behaviour test for 0x007311F0 CTCDoor::FrameUpdate(). It links the row's own object; the three functions that it calls are stand-ins.
// Expected from Fable.exe: UpdateAnimation always and first; then, by the trigger type at +0x28 of the definition (door +0x20), the person's update for 0, the script's for 1, none else.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include <new>
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDOORDEF
#define FABLE_RETAIL_CDOORDEF_MEMBERS
#define FABLE_RETAIL_VT_CTCDOOR
#include "engine/ETCInterfaceType.h"
#include "engine/CDoorDef.h"
#include "engine/CTCDoor.h"
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static unsigned char g_door[0x24], g_def[0x3c]; static char g_log[16];
static void Log(void* door, char what) { CHECK(door == (void*)g_door); g_log[strlen(g_log)] = what; }
void CTCDoor::UpdateAnimation() { Log(this, 'a'); }
void CTCDoor::UpdateOpenStatusTriggerTypePerson() { Log(this, 'p'); }
void CTCDoor::UpdateOpenStatusTriggerTypeScript() { Log(this, 's'); }
static const char* Run(long triggerType)
{
    memset(g_log, 0, sizeof g_log); memset(g_def, 0xAB, sizeof g_def); *(long*)(g_def + 0x28) = triggerType; *(void**)(g_door + 0x20) = g_def;
    ((CTCDoor*)g_door)->CTCDoor::FrameUpdate();
    return g_log;
}
int main()
{
    CHECK(strcmp(Run(0), "ap") == 0);
    CHECK(strcmp(Run(1), "as") == 0);
    CHECK(strcmp(Run(2), "a") == 0);
    CHECK(strcmp(Run(-1), "a") == 0);
    if (g_fails) return 1;
    printf("007311f0_TEST PASS\n");
    return 0;
}
