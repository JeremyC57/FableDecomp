// CGraphicFrameData::Release() -- drop one reference; on the last one destroy the frame data (Uninitialise when initialised, release the counted texture) and free it
// Leaf: ?Release@CGraphicFrameData@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0041C090, 78 bytes (row padded to 80), plain `ret`. No call in Fable.exe: every user expands it.
// Name: FableWin.pdb ?Release@CGraphicFrameData@@QAEXXZ, an inline function of lib_graphic_frame.hpp, line 37. The body is the member of
//   engine/CGraphicFrame.h, so the function is pick-any here as in retail.
// Body: `dec dword ptr [esi] ; jne` on the count at +0, then the expanded destructor (Uninitialise 0x009FCBA0 when IsInitialised, bit 4 of the
//   flag byte +0x1A, is set; the counted texture at +8: count down on its block, at zero the block's destroy function (+4) on the object (+8, in ecx) and
//   operator delete on the block), then operator delete 0x00BFE9BC on the frame data.
#define FABLE_RETAIL_CGRAPHICFRAME
#define FABLE_RETAIL_CGRAPHICFRAME_GETTEXTURE
#define FABLE_RETAIL_CGRAPHICFRAME_DTOR_FORCEINLINE
#include "engine/CGraphicFrame.h"
#include "stlport/fable_containers.h"
// Not retail: this instantiation only makes the compiler write the inline member.
template void std::_Destroy<CGraphicFrame>(CGraphicFrame*);
