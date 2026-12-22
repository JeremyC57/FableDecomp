// std::queue<CSubtitleRenderer::CSetTextInfo>::queue() -- an empty queue (the deque base constructor with count 0)
// Leaf: ??0?$queue@VCSetTextInfo@CSubtitleRenderer@@V?$deque@VCSetTextInfo@CSubtitleRenderer@@V?$allocator@VCSetTextInfo@CSubtitleRenderer@@@std@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00494168.
// Identity: no-argument constructor of member CSubtitleRenderer::TextInfoQueue; the STLport deque constructor takes an allocator, so this is the adaptor.
// Callee: the _Deque_base constructor of CSetTextInfo.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CSUBTITLERENDERER_SETTEXTINFO
#define FABLE_RETAIL_STLP_DEQUE_COPY_CTOR
#define FABLE_RETAIL_STLP_DEQUE_ALLOCATOR_CTOR
#define FABLE_RETAIL_STLP_DEQUE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_QUEUE
#define FABLE_RETAIL_STLP_QUEUE_CTOR
#include "fable_string.h"
#include "stlport/fable_deque.h"
#include "engine/CSubtitleRenderer.h"
template std::queue<CSubtitleRenderer::CSetTextInfo>::queue();
