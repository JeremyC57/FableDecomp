// CGraphicFrame::ReleaseData() -- drop this frame's reference to its frame data, destroying the data at the last reference
// Leaf: ?ReleaseData@CGraphicFrame@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0041C700, 94 bytes, plain `ret`, no caller.
// Name (descriptive, unit order): FableWin.pdb ?ReleaseData@CGraphicFrame@@AAEXXZ (0x01D2D310), directly after ??1CGraphicFrame@@QAE@XZ (0x01D2D2F0), both in the sprite unit. Retail holds two equal bodies in
//   that unit that nothing calls, 0x0041C150 and 0x0041C700; only that order tells them apart. ?UnInitialise@CGraphicFrame@@QAEXXZ is 0x00A00B90.
// Form: the member of the shared class; ~CGraphicFrame calls the private ReleaseData, both forced inline, so each keeps the whole release.
#define FABLE_RETAIL_CGRAPHICFRAME
#define FABLE_RETAIL_CGRAPHICFRAME_GETTEXTURE
#define FABLE_RETAIL_CGRAPHICFRAME_DTOR_FORCEINLINE
#define FABLE_RETAIL_CGRAPHICFRAME_RELEASEDATA
#include "engine/CGraphicFrame.h"
#include "stlport/fable_containers.h"
// scaffolding, not retail: this instantiation only makes the compiler emit the member
template void std::_Destroy<CGraphicFrame>(CGraphicFrame*);
