// Behaviour test for 0x005958F5: NUISystem::CFrontEndManager::Init
// linked with the row's own object: the order of the calls, what each is given, and the counts of the two banks.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
struct SCount { long Count; void* Delete; void* Data; }; struct SPointer { void* Data; SCount* Info; };                                          // CCountedPointer<T>
struct SVector { void** Start; void** Finish; void** EndOfStorage; };
static char g_front[0x100], g_manager[0x80], g_profiles, g_mesh, g_graphic, g_input, g_definitions; static SCount g_meshCount, g_graphicCount; static void* g_names[4]; static int g_nameCount;
extern "C" void __fastcall ClearTree(void* self) { CHECK(self == g_front + 0xC4); Log("clear"); }
extern "C" void* __fastcall GetManager() { return g_manager; }
extern "C" void __fastcall SetMesh(void* self, int, SPointer bank) { CHECK(self == g_manager && bank.Data == &g_mesh && bank.Info == &g_meshCount && g_meshCount.Count == 6); --bank.Info->Count; Log("mesh"); }   // a copy of its own
extern "C" void __fastcall SetDefinitions(void* self, int, void* definitions) { CHECK(self == g_manager && definitions == &g_definitions && *(void**)(g_manager + 0x20) == &g_input); Log("definitions"); }
extern "C" void* __fastcall GetProfiles() { return &g_profiles; }
extern "C" void __fastcall SetDefaults(void* self) { CHECK(self == &g_profiles && *(long*)(g_front + 0x98) == 0 && *(long*)(g_front + 0x9C) == 0); Log("defaults"); }
extern "C" void __fastcall GetNames(void* self, int, SVector* names) { CHECK(self == g_front && names->Start == 0 && names->Finish == 0 && names->EndOfStorage == 0); names->Start = g_names; names->Finish = g_names + g_nameCount; names->EndOfStorage = g_names + 4; Log("names"); }
extern "C" void __fastcall DeleteTemp(void* self, int, void** name) { char line[8]; CHECK(self == &g_profiles && name >= g_names && name < g_names + 4); sprintf(line, "temp%d", name - g_names); Log(line); }
extern "C" void __fastcall VectorDtor(SVector* self) { CHECK(self->Start == g_names && self->Finish == g_names + g_nameCount); Log("vector"); }
extern "C" void __fastcall ReleaseGraphic(SPointer* self) { CHECK(self->Data == &g_graphic && self->Info == &g_graphicCount); --self->Info->Count; Log("graphic-"); }
extern "C" void __fastcall ReleaseMesh(SPointer* self) { CHECK(self->Data == &g_mesh && self->Info == &g_meshCount); --self->Info->Count; Log("mesh-"); }
#pragma comment(linker, "/alternatename:?clear@?$_Rb_tree@VCWideString@@U?$pair@$$CBVCWideString@@_N@std@@U?$_Select1st@U?$pair@$$CBVCWideString@@_N@std@@@3@U?$less@VCWideString@@@3@V?$allocator@U?$pair@$$CBVCWideString@@_N@std@@@3@@std@@QAEXXZ=@ClearTree@4")
#pragma comment(linker, "/alternatename:?GetInstance@CManager@NUISystem@@SIPAV12@XZ=@GetManager@0")
#pragma comment(linker, "/alternatename:?SetMeshBank@CManager@NUISystem@@QAEXV?$CCountedPointer@VCMeshDataBank@@@@@Z=@SetMesh@16")
#pragma comment(linker, "/alternatename:?SetDefinitionManager@CManager@NUISystem@@QAEXPAVCDefinitionManager@@@Z=@SetDefinitions@12")
#pragma comment(linker, "/alternatename:?Get@CUserProfileManager@@SIAAV1@XZ=@GetProfiles@0")
#pragma comment(linker, "/alternatename:?SetDefaultValuesForNewProfile@CUserProfileManager@@QAEXXZ=@SetDefaults@4")
#pragma comment(linker, "/alternatename:?GetProfileNames@CFrontEndManager@NUISystem@@IAEXAAV?$vector@VCWideString@@V?$allocator@VCWideString@@@std@@@std@@@Z=@GetNames@12")
#pragma comment(linker, "/alternatename:?DeleteTempSavesForProfile@CUserProfileManager@@QAEXABVCWideString@@@Z=@DeleteTemp@12")
#pragma comment(linker, "/alternatename:??1?$vector@VCWideString@@V?$allocator@VCWideString@@@std@@@std@@QAE@XZ=@VectorDtor@4")
#pragma comment(linker, "/alternatename:?ReleaseData@?$CCountedPointer@VCGraphicDataBank@@@@QAEXXZ=@ReleaseGraphic@4")
#pragma comment(linker, "/alternatename:?ReleaseData@?$CCountedPointer@VCMeshDataBank@@@@QAEXXZ=@ReleaseMesh@4")
extern "C" void __fastcall Function(void* self, int, SPointer graphics, SPointer meshes, void* input, void* definitions);
#pragma comment(linker, "/alternatename:@Function@32=?Init@CFrontEndManager@NUISystem@@QAEXV?$CCountedPointer@VCGraphicDataBank@@@@V?$CCountedPointer@VCMeshDataBank@@@@PAVCInputManager@@PAVCDefinitionManager@@@Z")
static void Run(int names, const char* log)
{
    int i; memset(g_front, 0x5A, sizeof(g_front)); memset(g_manager, 0x5A, sizeof(g_manager)); g_nameCount = names; g_meshCount.Count = 5; g_graphicCount.Count = 3;
    SPointer graphics = { &g_graphic, &g_graphicCount }, meshes = { &g_mesh, &g_meshCount };
    Function(g_front, 0, graphics, meshes, &g_input, &g_definitions); EXPECT(log);
    CHECK(g_meshCount.Count == 4 && g_graphicCount.Count == 2);                // the arguments die, nothing else is kept here
    for (i = 0; i < 0x100; ++i) CHECK(g_front[i] == (i >= 0x98 && i < 0xA0 ? 0 : 0x5A));
    for (i = 0; i < 0x80; ++i) CHECK(i >= 0x20 && i < 0x24 || g_manager[i] == 0x5A);
}
int main()
{
    Run(0, "clear mesh definitions defaults names vector graphic- mesh- "); Run(1, "clear mesh definitions defaults names temp0 vector graphic- mesh- ");
    Run(3, "clear mesh definitions defaults names temp0 temp1 temp2 vector graphic- mesh- ");
    printf(g_fails ? "005958f5_TEST FAIL\n" : "005958f5_TEST PASS\n");
    return g_fails ? 1 : 0;
}
