// Behaviour test for 0x007E88F0 CTCDCameraPoint::OnSerialise(CPersistContext&, bool). It links the row's own object.
// From the code in Fable.exe: nothing is transferred when the mode at +0x18 of the context is 1 or 3; otherwise four values go through Transfer, each with a default of zero, and the point type is read into a long first.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include <new>
#include "engine/CTCDCameraPoint.h"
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
static bool g_values[3]; static long g_type;
template<> void CPersistContext::Transfer<bool>(const char* name, bool& value, const bool& initial)
{
    static int next; CHECK((void*)this == (void*)g_blob && !initial); strcat(g_log, name); Log("+", &value); value = g_values[next++ % 3];
}
template<> void CPersistContext::Transfer<long>(const char* name, long& value, const long& initial) { CHECK(initial == 0); strcat(g_log, name); Log("+", &value); value = g_type; }
struct Maker : public CTCDCameraPoint { static void Run(CTCDCameraPoint* p) { p->CTCDCameraPoint::OnSerialise(*(CPersistContext*)g_blob, false); } };
int main()
{
    memset(g_object, 0xAB, sizeof g_object);
    CTCDCameraPoint* point = (CTCDCameraPoint*)g_object;
    static const long saving[2] = { 1, 3 }, loading[3] = { 0, 2, 4 };
    for (int i = 0; i < 2; ++i) { At<long>(g_blob, 0x18) = saving[i]; Maker::Run(point); CHECK(g_log[0] == 0 && Only(0, 0)); }
    for (int k = 0; k < 3; ++k) {
        g_log[0] = 0; g_values[0] = k != 0; g_values[1] = k == 0; g_values[2] = k == 1; g_type = k + 5; At<long>(g_blob, 0x18) = loading[k]; Maker::Run(point);
        CHECK(strcmp(g_log, "CutInto+c CutOutOf+d TestAngleBeforeActivation+e PointType+local ") == 0);
        CHECK(At<bool>(g_object, 0xc) == (k != 0) && At<bool>(g_object, 0xd) == (k == 0) && At<bool>(g_object, 0xe) == (k == 1) && At<long>(g_object, 0x10) == k + 5);
        CHECK(Only(0xc, 0x14) && g_object[0xf] == 0xAB);
    }
    if (g_fails) { printf("log %s\n", g_log); return 1; }
    printf("007e88f0_TEST PASS\n");
    return 0;
}
