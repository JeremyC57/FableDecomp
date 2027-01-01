// Behaviour test for 0x005E4430, CTCQuestCompletionUI::Activate looks up every trophy with CDefinitionManager::GetDef<CThingObjectDef>: the definition of the index goes into the pointer, counted; the one before is let go; no definition, no change. Runs the row's object.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { if (++g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(const void* object, int offset) { return *(T*)((char*)object + offset); }
static unsigned int g_random = 1;
static int Random(int n) { g_random = g_random * 1103515245u + 12345u; return (int)((g_random >> 12) % (unsigned int)n); }
extern "C" void __cdecl NeverCalled() { printf("a function ran that no path of this test reaches\n"); exit(2); }       // class table entries and the like: the names only have to exist
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:??4?$list@VCBoast@CQuestManager@@V?$allocator@VCBoast@CQuestManager@@@std@@@std@@QAEAAV01@ABV01@@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@PBD@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:??4CWideString@@QAEABV0@ABV0@@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:??9CCharString@@QBE_NABV0@@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?Close@CPlayerGui@@QAEX_N@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?CreateComponent@CManager@NUISystem@@QAEPAVCComponent@2@ABVCCharString@@_N@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?GFGetTime@@YINXZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?Get@CGameDefinitionManager@@SIAAV1@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetInstance@CManager@NUISystem@@SIPAV12@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetQuestObjective@CTCQuestCard@@QBE?AVCWideString@@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetQuestSummary@CTCQuestCard@@QBE?AVCWideString@@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetSuccessSummary@CTCQuestCard@@QBE?AVCWideString@@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?IsTrophy@CTCInventoryItem@@SI_NJ@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A=_NeverCalled")
#pragma comment(linker, "/alternatename:?PClass@?$CTBaseSingletonNoDefaultAlloc@VCQuestManager@@@@0V?$CCountedPointer@VCQuestManager@@@@A=_NeverCalled")
#pragma comment(linker, "/alternatename:?clear@?$_List_base@VCBoast@CQuestManager@@V?$allocator@VCBoast@CQuestManager@@@std@@@std@@QAEXXZ=_NeverCalled")
struct Definition { void** Table; int Count; int Old; }; static Definition g_def[4]; static int g_deleted, g_asked; static char g_manager[4];
extern "C" void __fastcall Deleted(Definition* d) { CHECK(d->Count == 0); ++g_deleted; }
extern "C" Definition** __fastcall Lookup(void* self, void*, Definition** result, long index) { CHECK(self == g_manager && index > 0); ++g_asked; Definition* d = index < 5 ? &g_def[index - 1] : 0; if (d) ++d->Count; *result = d; return result; }
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@J@Z=@Lookup@16")
extern "C" int __fastcall GetDef(const void* manager, void*, long index, Definition** out);
#pragma comment(linker, "/alternatename:@GetDef@16=??$GetDef@VCThingObjectDef@@@CDefinitionManager@@QBE_NJPAV?$CDefPointer@$$CBVCThingObjectDef@@@@@Z")
int main()
{
    static void* table[2] = { 0, (void*)Deleted }; int i;
    for (int turn = 0; turn < 20000; ++turn) {
        for (i = 0; i < 4; ++i) { g_def[i].Table = table; g_def[i].Count = g_def[i].Old = Random(3); } g_deleted = g_asked = 0; int held = Random(5), index = Random(9) - 2; Definition *out = held ? &g_def[held - 1] : 0, *was = out; if (was) { ++was->Count; ++was->Old; }
        Definition* d = index > 0 && index < 5 ? &g_def[index - 1] : 0; if (d && !d->Count) d->Count = d->Old = 1; int got = GetDef(g_manager, 0, index, &out) & 0xFF;
        CHECK((got != 0) == (d != 0) && g_asked == (index > 0) && out == (d ? d : was)); if (d && was != d) { ++d->Old; if (was) --was->Old; }
        for (i = 0; i < 4; ++i) CHECK(g_def[i].Count == g_def[i].Old); CHECK(g_deleted == (d && was && was != d && was->Count == 0));
    }
    printf(g_fails ? "005e4430_TEST FAIL\n" : "005e4430_TEST PASS\n");
    return g_fails ? 1 : 0;
}
