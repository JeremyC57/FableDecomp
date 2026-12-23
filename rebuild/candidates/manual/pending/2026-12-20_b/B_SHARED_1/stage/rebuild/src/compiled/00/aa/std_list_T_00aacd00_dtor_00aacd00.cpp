// std::_List_base<CCountedPointer<CSoundEmitterLH::CActiveSound> >::~_List_base() -- STLport 4.6 _list.h: clear(), then the node freed
// Leaf: ??1?$_List_base@V?$CCountedPointer@VCActiveSound@CSoundEmitterLH@@@@V?$allocator@V?$CCountedPointer@VCActiveSound@CSoundEmitterLH@@@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AACD00; unreferenced in retail (no call, no data).
// Identity: it calls 0x00AACC60, the clear() of CSoundEmitterLH::ActiveSounds (bound by ~CSoundEmitterLH 0x00AAC4F0). The twin 0x00AACD80 has
//   the same body: the lower one is ~_List_base, the higher one ~list, as in 0x00442330 / 0x00443290 (descriptive_names.tsv line).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE                  // 0x00AACC60
#include "engine/CSoundEmitterLH.h"
template std::_List_base<CCountedPointer<CSoundEmitterLH::CActiveSound>, std::allocator<CCountedPointer<CSoundEmitterLH::CActiveSound> > >::~_List_base();
