// CTCCarryable::OnKill @ 0047c880  (51 bytes)
// __fastcall, void, modeled as __fastcall(this in ecx).
//
// Retail idiom:
//   esi = this
//   if (this->m4 != 0) {
//       this->_M_erase( this->m0->f4 );   // __fastcall, one int arg
//       this->m0->f8 = this->m0;        // reloads this->m0 each store
//       this->m0->f4 = 0;
//       this->m0->fc = this->m0;
//       this->m4 = 0;
//   }
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/004cff70 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?clear@?$_Rb_tree@KKU?$_Identity@K@std@@U?$less@K@2@V?$allocator@K@2@@std@@QAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_STLP_SET
#include "fable_compiler.h"
#include "stlport/fable_map.h"
template void std::_Rb_tree<unsigned long, unsigned long, std::_Identity<unsigned long>, std::less<unsigned long>, std::allocator<unsigned long> >::clear();
