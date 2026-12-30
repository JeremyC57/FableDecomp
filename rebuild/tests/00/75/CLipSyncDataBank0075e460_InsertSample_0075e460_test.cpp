// Behaviour test for 0x0075E460: CTCCameraPointScriptedSpline::EditUpdateInsert
// A key of the camera's place and direction with the two numbers of the selected key goes in before that key and is the selected one then; without a selection only the splines are rebuilt.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static int g_sink, g_on; static void Poison() { unsigned char b[1200]; g_on = 1; memset(b, 0x5B, sizeof b); g_sink += b[g_fails & 1023]; }                                  // so that a lost start value on the stack shows
struct Key { float Numbers[12]; long Name; long Last; }; static char g_self[0x80], g_camera[0x40]; static Key g_keys[3];
extern "C" void __fastcall Function(char* self, void*, void* camera);
#pragma comment(linker, "/alternatename:@Function@12=?EditUpdateInsert@CTCCameraPointScriptedSpline@@QAEXABVCCamera@@@Z")
extern "C" Key* __fastcall MakeKey(Key* self, void*, void* place, void* direction, float view, float speed, float a, float b, float c) { CHECK(place == g_camera && direction == g_camera + 0x18 && view == 0.75f && speed == 3.5f && a == 1 && b == 2 && c == 0); self->Name = 77; Log("key"); return self; }
extern "C" Key* __fastcall Insert(void* keys, void*, Key* position, const Key* x) { CHECK(keys == g_self + 0x68 && position == &g_keys[1] && x->Name == 77); Log("insert"); return &g_keys[2]; }
extern "C" void __fastcall FreeName(long* name) { CHECK(*name == 77); Log("name"); }
extern "C" void __fastcall Splines(char* self) { CHECK(self == g_self); Log("splines"); }
#pragma comment(linker, "/alternatename:??0CKeyCamera@CTCCameraPointScriptedSpline@@QAE@ABVC3DVector@@0MMMMM@Z=@MakeKey@36")
#pragma comment(linker, "/alternatename:?insert@?$vector@VCKeyCamera@CTCCameraPointScriptedSpline@@V?$allocator@VCKeyCamera@CTCCameraPointScriptedSpline@@@std@@@std@@QAEPAVCKeyCamera@CTCCameraPointScriptedSpline@@PAV34@ABV34@@Z=@Insert@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@FreeName@4")
#pragma comment(linker, "/alternatename:?UpdateSplines@CTCCameraPointScriptedSpline@@AAEXXZ=@Splines@4")
int main()
{
    g_keys[1].Numbers[7] = 0.75f; g_keys[1].Numbers[9] = 3.5f; At<Key*>(g_self, 0x68) = g_keys; At<Key*>(g_self, 0x6C) = g_keys + 3; At<Key*>(g_self, 0x74) = g_keys + 1; Poison(); Function(g_self, 0, g_camera); EXPECT("key insert name splines "); CHECK(At<Key*>(g_self, 0x74) == g_keys + 2);
    At<Key*>(g_self, 0x74) = g_keys + 3; Poison(); Function(g_self, 0, g_camera); EXPECT("splines "); CHECK(At<Key*>(g_self, 0x74) == g_keys + 3);
    printf(g_fails ? "0075e460_TEST FAIL\n" : "0075e460_TEST PASS\n");
    return g_fails ? 1 : 0;
}
