// Behaviour test for 0x007A6650: NTCMessages::CMessageOnMeshReplaced::CMessageOnMeshReplaced() -- a message without members
// It links the row's own object. Expected from the code of Fable.exe: the constructor of CBaseClass, then the class table; no other memory changes.
// The callees are stand-ins that note their turn.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[1024]; static char g_object[0x300], g_thing[0x100], g_graphic[0x80];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
static void Log(const char* what, const void* where) { sprintf(g_log + strlen(g_log), "%s+%x ", what, (unsigned)((const char*)where - g_object)); }      // with the offset in the object
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void* Table0[];
#pragma comment(linker, "/alternatename:_Table0=??_7CMessageOnMeshReplaced@NTCMessages@@6B@")
// What the constructor has to leave: memory that it does not name keeps the 0xAB that it had.
static char g_want[sizeof g_object];
static void Prepare() { memset(g_object, 0xAB, sizeof g_object); memset(g_want, 0xAB, sizeof g_want); g_log[0] = 0; }
template<class T> static void Want(int offset, T value) { memcpy(g_want + offset, &value, sizeof value); }
static void Zero(int offset, int size) { memset(g_want + offset, 0, size); }
static void Compare() { for (int i = 0; i < (int)sizeof g_object; ++i) if (g_object[i] != g_want[i]) { ++g_fails; printf("offset %x is %02x, expected %02x\n", i, (unsigned char)g_object[i], (unsigned char)g_want[i]); } }
extern "C" void* __fastcall Function(void* object);
extern "C" void* __fastcall Base(void* object) { Log("base", object); return object; }
#pragma comment(linker, "/alternatename:??0CBaseClass@@QAE@XZ=@Base@4")
#pragma comment(linker, "/alternatename:@Function@4=??0CMessageOnMeshReplaced@NTCMessages@@QAE@XZ")
extern "C" void __cdecl Unused() { CHECK(false); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetType@CMessageBase@NTCMessages@@UBEKXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetType@CMessageOnMeshReplaced@NTCMessages@@UBEKXZ=_Unused")
#pragma comment(linker, "/alternatename:?SendMessageW@CThing@@QAEXABVCMessageBase@NTCMessages@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetAsChanged@CTCGraphicAppearance@NGraphicAppearance@@QAEXK@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetPhysicsMeshInfoFromGraphic@CTCPhysicsBase@@QAEXABVCEngineGraphic@@@Z=_Unused")
void operator delete(void*) { CHECK(false); }
int main()
{
    Prepare(); void* made = Function(g_object); CHECK(made == g_object); EXPECT("base+0 "); Want(0, (void*)Table0); Compare();
    printf(g_fails ? "007a6650_TEST FAIL\n" : "007a6650_TEST PASS\n");
    return g_fails ? 1 : 0;
}
