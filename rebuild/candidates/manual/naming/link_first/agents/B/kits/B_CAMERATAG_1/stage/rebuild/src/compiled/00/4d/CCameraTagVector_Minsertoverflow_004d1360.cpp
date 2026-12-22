// std::vector<std::pair<float, CSubtitledMessage::CCameraTag> >::_M_insert_overflow -- STLport 4.6: grow to size + max(size, n), copy both halves and construct the new elements between them
// Leaf: ?_M_insert_overflow@?$vector@U?$pair@MVCCameraTag@CSubtitledMessage@@@std@@V?$allocator@U?$pair@MVCCameraTag@CSubtitledMessage@@@std@@@2@@std@@IAEXPAU?$pair@MVCCameraTag@CSubtitledMessage@@@2@ABU32@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D1360, 247 bytes (+9 int3 padding), `ret 14h`. Label correction: the catalog's
//   "CSubtitledMessage::ReserveAndInsertCameraTags" is propagated; the body is the STLport member of the CameraTags vector
//   map's vector (element 28 bytes: the 0x92492493 / sar 4 divide, `imul 1Ch`), called from push_back 0x004D1934.
// Callees (`/Gr` SGI-style free templates, `__fastcall`): __uninitialized_copy 0x004CFA10 (first ecx, last edx, result +
//   tag on the stack), __uninitialized_fill_n 0x004CFA70 (first ecx, n edx, x + tag on the stack); CRT malloc 0x00BFEA0E
//   / free 0x00BFEA14. The element destructor is trivial, so _M_clear is only the null-tested free.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSUBTITLEDMESSAGE_PASS29
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CVectorMap.h"
#include "engine/CSubtitledMessage.h"
template void std::vector<std::pair<float, CSubtitledMessage::CCameraTag> >::_M_insert_overflow(std::pair<float, CSubtitledMessage::CCameraTag>*, const std::pair<float, CSubtitledMessage::CCameraTag>&, const std::__false_type&, unsigned int, bool);
