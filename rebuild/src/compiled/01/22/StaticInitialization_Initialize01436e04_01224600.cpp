// dynamic initializer for float g_CUnprovenCosThreshold_01436e04 @ 0x01436E04 = (float)(cos(0.47123894) * 13000)
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01224600, 21 bytes: fld qword ptr [0x12a1140] ; fcos ; fmul dword ptr [0x12a1138] ; fstp ; ret.
// Names: the value is that of CLOUD_MAX_XY_DIAMETER (0x01224830). No other place in Fable.exe holds the address of this float; its name is descriptive.
#include <math.h>
#ifdef _MSC_VER
#pragma intrinsic(cos)
#endif

static const float CLOUD_LOW_ANGLE = 0.47123894f;
float g_CUnprovenCosThreshold_01436e04 = cos(CLOUD_LOW_ANGLE) * 13000.0f;   // 0x01436E04
