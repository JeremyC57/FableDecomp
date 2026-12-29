// dynamic initializer of the static object `cpuInfo` (CSalCpuInfo) -- run the CPU detection at start-up unless it has already run
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01224C20, 15 bytes, in `.text$yc`, reached from the .CRT$XCU table; a tail jump to the detection.
// Identity: `if (!CSalCpuInfo::m_bInitialized) CSalCpuInfo::Initialize();` (0x0143BC78, 0x00C52E40) is the inline constructor of CSalCpuInfo. GameCODA SDK 2.10 has one such
//   initializer: _$E1 in ReverbDspModule.obj (CODAApi.lib and CODAApiDbg.lib); the debug records name its object cpuInfo and the header envfx\rvbcpuinfo.h.
//   Fable.exe's functions of that object are 0x00C74360..0x00C74480.
// Shape: an empty object with an inline constructor and no destructor (no atexit registration).
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#include "engine/CSalCpuInfo.h"

static CSalCpuInfo cpuInfo;
