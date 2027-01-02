// Behaviour test of 0x00A555C0, the scalar deleting destructor of C3DAnimation2, run on the object of 0x00A4EE10, which writes it together with the class table.
// The destructor and operator delete are stand-ins. The function calls the destructor once with its object, then frees the object only if bit 0 of the flag is set, and returns the object.
#include <stdio.h>
#include <stdlib.h>
static int g_step, g_ended, g_freed; static void* g_endedWhat; static void* g_freedWhat;
void __cdecl operator delete(void* p) { g_freed = ++g_step; g_freedWhat = p; }
extern "C" void __fastcall EndObject(void* self) { g_ended = ++g_step; g_endedWhat = self; }
extern "C" void* __fastcall Subject(void* self, unsigned long, unsigned int flags);
int main()
{
    static const unsigned int flags[] = { 0, 1, 2, 3, 0xfffffffe, 0xffffffff, 0x100, 0x101 }; static char object[64]; int fails = 0;
    for (int i = 0; i < 8; ++i) {
        for (int k = 0; k < 64; ++k) object[k] = (char)(k + 1);
        g_step = g_ended = g_freed = 0; g_endedWhat = g_freedWhat = 0; void* self = object + 16;
        if (Subject(self, 0, flags[i]) != self) { ++fails; printf("flags %x: another result\n", flags[i]); }
        if (g_ended != 1 || g_endedWhat != self) { ++fails; printf("flags %x: the destructor is not the first call, or has another object\n", flags[i]); }
        if (flags[i] & 1 ? g_freed != 2 || g_freedWhat != self || g_step != 2 : g_step != 1) { ++fails; printf("flags %x: freed %d, %d calls\n", flags[i], g_freed, g_step); }
        for (int k = 0; k < 64; ++k) if (object[k] != (char)(k + 1)) { ++fails; printf("flags %x: byte %d is written\n", flags[i], k); break; }
    }
    printf(fails ? "FAIL\n" : "PASS_00a555c0\n"); return fails != 0;
}
#pragma comment(linker, "/alternatename:@Subject@12=??_GC3DAnimation2@@UAEPAXI@Z")
#pragma comment(linker, "/alternatename:??1C3DAnimation2@@UAE@XZ=@EndObject@4")
// The other names belong to functions of that file which this test does not call.
extern "C" void __cdecl Outside() { printf("a function outside the test was called\n"); exit(1); }
#pragma comment(linker, "/alternatename:??0C3DAnimationStats@@QAE@XZ=_Outside")
#pragma comment(linker, "/alternatename:??0CSimpleMemoryPool@@QAE@KK@Z=_Outside")
#pragma comment(linker, "/alternatename:??_GCMovableResource@@UAEPAXI@Z=_Outside")
#pragma comment(linker, "/alternatename:?CanRelocateData@C3DAnimation2@@UBE_NJ@Z=_Outside")
#pragma comment(linker, "/alternatename:?CanRelocateData@CMovableResource@@UBE_NJ@Z=_Outside")
#pragma comment(linker, "/alternatename:?GetDeltaMovement@C3DAnimation2@@UBEXAAVCMatrix3x4@@MM@Z=_Outside")
#pragma comment(linker, "/alternatename:?GetMovementAtTime@C3DAnimation2@@UBE?AVC3DVector@@M@Z=_Outside")
#pragma comment(linker, "/alternatename:?GetMovementOffsetAtTime@C3DAnimation2@@UBE?AVC3DVector@@M@Z=_Outside")
#pragma comment(linker, "/alternatename:?GetRotationAtTime@C3DAnimation2@@UBE?AVCQuaternion@@M@Z=_Outside")
#pragma comment(linker, "/alternatename:?HasRotation@C3DAnimation2@@UBE_NXZ=_Outside")
#pragma comment(linker, "/alternatename:?RelocateData@C3DAnimation2@@UAEXJPAX0J@Z=_Outside")
#pragma comment(linker, "/alternatename:?Validate@CBaseObject@@UBEXXZ=_Outside")
#pragma comment(linker, "/alternatename:?Verify@CMovableResource@@UBEKXZ=_Outside")
