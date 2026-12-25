// Behaviour test for 0x00578797 CTCInventoryExperience::OnSerialise(CPersistContext&, bool). It links the row's own object.
// From the code in Fable.exe: the flag at +0x1a0 and the vector at +0x248 are transferred, in this order, under the names OpenedExperienceSpending and TutorialsPlayed.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include <new>
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CBASE_ORIGINAL_MEMBERS_PASS22
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE_SPENDEVENT
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE_SPENDINFO
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE_MENULIST
#define FABLE_RETAIL_VT_CTCINVENTORYEXPERIENCE
#include "rebuild_abi.h"
#include "engine/EHeroTrainableStatType.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CTCInventoryExperience.h"
#include "engine/CPersistContext.h"
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static unsigned char g_object[0x400], g_blob[0x400], g_thing[0x100]; static char g_log[2048];
template<class T> static T& At(void* p, int offset) { return *(T*)((char*)p + offset); }
static bool Only(int from, int to) { for (int i = 0; i < (int)sizeof g_object; ++i) if ((i < from || i >= to) && g_object[i] != 0xAB) return false; return true; }    // nothing else in the object changed
static void Log(const char* what, const void* where)            // what ran, and for which offset of the object
{
    unsigned offset = (unsigned)((const char*)where - (const char*)g_object);
    if (offset < 0x400) sprintf(g_log + strlen(g_log), "%s%x ", what, offset); else sprintf(g_log + strlen(g_log), "%slocal ", what);
}
template<> void CPersistContext::Transfer<bool>(const char* name, bool& value) { CHECK((void*)this == (void*)g_blob); strcat(g_log, name); Log("+", &value); }
template<> void CPersistContext::TransferVector<CCharString>(const char* name, std::vector<CCharString, std::allocator<CCharString> >& value) { CHECK((void*)this == (void*)g_blob); strcat(g_log, name); Log("+", &value); }
int main()
{
    memset(g_object, 0xAB, sizeof g_object);
    CTCInventoryExperience* experience = (CTCInventoryExperience*)g_object;
    experience->CTCInventoryExperience::OnSerialise(*(CPersistContext*)g_blob, false);
    experience->CTCInventoryExperience::OnSerialise(*(CPersistContext*)g_blob, true);
    CHECK(strcmp(g_log, "OpenedExperienceSpending+1a0 TutorialsPlayed+248 OpenedExperienceSpending+1a0 TutorialsPlayed+248 ") == 0 && Only(0, 0));
    if (g_fails) { printf("log %s\n", g_log); return 1; }
    printf("00578797_TEST PASS\n");
    return 0;
}
