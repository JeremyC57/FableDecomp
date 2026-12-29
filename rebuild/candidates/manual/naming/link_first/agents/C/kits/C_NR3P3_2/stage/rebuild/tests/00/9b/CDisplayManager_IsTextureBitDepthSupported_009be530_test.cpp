// Behaviour test for 0x009BE530 CDisplayManager::IsTextureBitDepthSupported, linked with the row object.
// The format table GD3DFormats 0x0129BA40 is a short one of the test; the Direct3D object is a plain slot table whose slot 10 (CheckDeviceFormat)
// records its arguments and accepts one format.
#include "engine/CD3DFormatInfo.h"
#include <stdio.h>
#include <string.h>

class CDisplayManager { public:
    unsigned char Bytes[0x2cc];
    bool IsTextureBitDepthSupported(unsigned long bit_depth);       // the row
};

#define F(n) ((_D3DFORMAT)(n))
extern const CD3DFormatInfo GD3DFormats[] = {
    { F(0),  PF_TYPE_NULL,    0, 0, 0, 0, 0, 0, false },
    { F(20), PF_TYPE_RGBA,   24, 0, 8, 8, 8, 0, false },
    { F(21), PF_TYPE_RGBA,   32, 8, 8, 8, 8, 0, false },
    { F(75), PF_TYPE_DEPTH,  16, 0, 0, 0, 0, 0, false },
    { F(22), PF_TYPE_RGBA,   32, 0, 8, 8, 8, 0, false },
    { F(23), PF_TYPE_RGBA,   16, 0, 5, 6, 5, 0, false },
    { F(0),  PF_TYPE_UNKNOWN, -1, 0, 0, 0, 0, 0, false },
    { F(99), PF_TYPE_RGBA,   64, 0, 0, 0, 0, 0, false },            // behind the end marker: never seen
};

static int g_calls = 0, g_wrong = 0; static long g_accept = 0; static long g_seen[8];
static void* g_object[1]; static void* g_slots[17];
static long __stdcall CheckDeviceFormat(void* self, unsigned int adapter, long type, long mode, unsigned long usage, unsigned long rtype, long format)
{
    if (self != g_object || adapter != 7 || type != 5 || mode != 22 || usage != 0 || rtype != 3) ++g_wrong;
    if (g_calls < 8) g_seen[g_calls] = format;
    ++g_calls;
    return format == g_accept ? 0 : (long)0x8876086A;               // D3DERR_NOTAVAILABLE
}
static long __stdcall WrongSlot(void*) { ++g_wrong; return -1; }

static CDisplayManager g_manager;
static bool Ask(unsigned long depth, long accept) { g_calls = 0; g_accept = accept; return g_manager.IsTextureBitDepthSupported(depth); }

int main()
{
    int bad = 0, i;
    for (i = 0; i < 17; ++i) g_slots[i] = (void*)&WrongSlot;
    g_slots[10] = (void*)&CheckDeviceFormat;
    g_object[0] = g_slots;
    memset(g_manager.Bytes, 0x5A, sizeof g_manager.Bytes);
    *(void**)(g_manager.Bytes + 0x54) = g_object;                   // D3D
    *(long*)(g_manager.Bytes + 0x5c) = 5;                           // D3DDeviceCaps.DeviceType
    *(long*)(g_manager.Bytes + 0x60) = 7;                           // D3DDeviceCaps.AdapterOrdinal
    *(long*)(g_manager.Bytes + 0x1c4) = 22;                         // CurrentMode.Format

    if (!Ask(32, 21) || g_calls != 1 || g_seen[0] != 21) bad |= 1;                       // the first match is taken
    if (!Ask(32, 22) || g_calls != 2 || g_seen[0] != 21 || g_seen[1] != 22) bad |= 2;    // refused, the next match is asked
    if (Ask(32, 0) || g_calls != 2) bad |= 4;                                             // both refused
    if (!Ask(16, 23) || g_calls != 1 || g_seen[0] != 23) bad |= 8;                       // the depth format of 16 bits is not asked
    if (Ask(64, 99) || g_calls != 0) bad |= 16;                                          // behind the end
    if (Ask(0, 0) || g_calls != 0) bad |= 32;                                            // the empty record is no RGBA format
    if (!Ask(24, 20) || g_calls != 1) bad |= 128;                                         // the records from the first on are seen
    if (g_wrong) bad |= 64;
    if (bad) { printf("FAIL %d wrong %d\n", bad, g_wrong); return 1; }
    printf("CDisplayManager_009be530_TEST PASS\n");
    return 0;
}
