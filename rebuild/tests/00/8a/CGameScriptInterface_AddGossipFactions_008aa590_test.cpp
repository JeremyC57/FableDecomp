// Behaviour test for 0x008AA590 CGameScriptInterface::AddGossipFactions(CCharString category), linked with the row object. The member is called through
// its linker name on a block of storage that it must not touch. The two CCharString functions and CTCAIScratchpad::AddGossipFactions 0x008AEAC0 are
// stubs that write down what they get: one copy is made of the argument, the copy goes to 0x008AEAC0 and is destroyed there, then the argument is
// destroyed.
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#define FABLE_RETAIL_CTCAISCRATCHPAD_ADDGOSSIPFACTIONS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/ETCInterfaceType.h"
#include "engine/CTCAIScratchpad.h"
#include <stdio.h>
#include <string.h>

struct CRaw { void RowAddGossipFactions(long category); };
#pragma comment(linker, "/alternatename:?RowAddGossipFactions@CRaw@@QAEXJ@Z=?AddGossipFactions@CGameScriptInterface@@UAEXVCCharString@@@Z")

static char g_log[128];
static void Note(const char* what, long value) { sprintf(g_log + strlen(g_log), "%s%ld ", what, value); }
CCharString::CCharString(const CCharString& other) { long v = *(const long*)&other; Note("copy", v); *(long*)this = v + 1; }
CCharString::~CCharString() { Note("dtor", *(long*)this); }
void __fastcall CTCAIScratchpad::AddGossipFactions(CCharString name) { Note("add", *(long*)&name); }

int main()
{
    long object[4] = { 11, 22, 33, 44 };
    ((CRaw*)object)->RowAddGossipFactions(70);
    if (strcmp(g_log, "copy70 add71 dtor71 dtor70 ") != 0) { printf("FAIL calls: %s\n", g_log); return 1; }
    if (object[0] != 11 || object[1] != 22 || object[2] != 33 || object[3] != 44) { printf("the object changed\n"); return 2; }
    printf("PASS_008aa590\n");
    return 0;
}
