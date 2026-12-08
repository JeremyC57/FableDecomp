// Behaviour test for CSalOutputKS::Create (0x00C5E4E0): a copy of the row's control flow on stand-in loader / COM / file calls.
// Fails (false) when dsound.dll does not load, has no DllGetClassObject (library freed), CreateInstance fails (factory released,
// library freed) or the property Get fails (both interfaces released, library freed); a null GUID searches for GUID_NULL; on success
// the found interface path is opened read/write, overlapped, and the result is whether the handle is valid.
#include <stdio.h>
#include <string.h>
struct G { unsigned long a; unsigned short b, c; unsigned char d[8]; };
static int loadOk, procOk, createOk, getOk, fileOk, freed, released, opened;
static G seenGuid; static char path[260];
struct Desc { G DeviceId; char Interface[260]; };
static bool Create(const G* pGuid, void** outHandle)
{
    static const G nullGuid = { 0, 0, 0, { 0 } };
    if (!loadOk) return false;
    if (!procOk) { ++freed; return false; }
    if (!createOk) { ++released; ++freed; return false; }
    if (!pGuid) pGuid = &nullGuid;
    Desc desc; desc.DeviceId = *pGuid;
    long result = getOk ? 0 : 1;
    if (result == 0) { seenGuid = desc.DeviceId; strcpy(desc.Interface, "\\\\?\\ks#device"); }
    released += 2; ++freed;
    if (result != 0) return false;
    strcpy(path, desc.Interface); ++opened;
    *outHandle = fileOk ? (void*)0x1234 : (void*)(long)-1;
    return *outHandle != (void*)(long)-1;
}
int main()
{
    int fails = 0; void* h = 0;
    loadOk = 0; if (Create(0, &h) || freed) ++fails;
    loadOk = 1; procOk = 0; if (Create(0, &h) || freed != 1) ++fails;
    procOk = 1; createOk = 0; freed = 0; if (Create(0, &h) || freed != 1 || released != 1) ++fails;
    createOk = 1; getOk = 0; freed = 0; released = 0; if (Create(0, &h) || freed != 1 || released != 2 || opened) ++fails;
    G want = { 0x11223344, 5, 6, { 1, 2, 3, 4, 5, 6, 7, 8 } };
    getOk = 1; fileOk = 1; if (!Create(&want, &h) || h != (void*)0x1234 || seenGuid.a != 0x11223344 || strcmp(path, "\\\\?\\ks#device")) ++fails;
    fileOk = 0; if (Create(0, &h) || seenGuid.a != 0 || seenGuid.d[7] != 0) ++fails;
    printf(fails ? "00c5e4e0_TEST FAIL\n" : "00c5e4e0_TEST PASS\n");
    return fails ? 1 : 0;
}