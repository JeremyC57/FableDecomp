// CGraphicDataBank::NotifyBankOpened(): vftable slot of CGraphicDataBank (retail RTTI); forwards to the private CGraphicDataBank::InitFrames()
// 0x009FF440 (?InitFrames@CGraphicDataBank@@AAEXXZ, the tail `jmp`).
// Leaf: ?NotifyBankOpened@CGraphicDataBank@@MAEXXZ
// Naming (PLAN5 agent A, E3): was a free-function forwarder stand-in (CGraphicDataBank_NotifyBankOpened); now the member on
// engine/CGraphicDataBank.h (the PASS22 branch, which declares both; the header's own contract defines FABLE_RETAIL_CRESOURCELIST).
class CDataInputStream; class CDataOutputStream;   // used by the PASS22 declarations (the DELAYS_PASS23 branch declares them)
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CGRAPHICDATABANK_ORIGINAL_METHODS_PASS22
#include "engine/CGraphicDataBank.h"
void CGraphicDataBank::NotifyBankOpened() { InitFrames(); }
