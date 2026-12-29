// dynamic initializer for const float CLOUD_MAX_XY_DIAMETER @ 0x0143782C = (float)(cos(0.47123894) * 13000)
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01224830, 21 bytes: fld qword ptr [0x12a1140] ; fcos ; fmul dword ptr [0x12a1138] ; fstp ; ret.
// Names: CLOUD_LOW_ANGLE and CLOUD_MAX_XY_DIAMETER as in the reader CEngineSkyRenderer::BuildCloudMesh 0x00B61DD0.
#include <math.h>
#ifdef _MSC_VER
#pragma intrinsic(cos)
#endif

static const float CLOUD_LOW_ANGLE = 0.47123894f;
static const float CLOUD_MAX_XY_DIAMETER = cos(CLOUD_LOW_ANGLE) * 13000.0f;   // 0x0143782C
