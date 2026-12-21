// boost::scoped_ptr<LHNetworkLib::LHHttp2>::get() const -- returns the held pointer (`mov eax,[ecx] ; ret`).
// Leaf: ?get@?$scoped_ptr@VLHHttp2@LHNetworkLib@@@boost@@QBEPAVLHHttp2@LHNetworkLib@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00564B80, 3 bytes.
// Referenced only by address: CTCHeroOnlineScoreboard::AbortWithMessage 0x00563410 tests its scoped_ptr with Boost 1.30's safe-bool idiom
//   (`neg ; sbb ; test edx,offset get`), so the image needs the out-of-line instance although nothing calls it.
//   tools/function_partition.py takes only push / mov immediates as code pointers and listed it as unreferenced.
// Name: the member is boost::scoped_ptr<LHNetworkLib::LHHttp2> PHttp; FableWin.pdb ??B?$scoped_ptr@VLHHttp2@LHNetworkLib@@@boost@@ (operator bool).
#define FABLE_RETAIL_SCOPED_PTR
#include "boost/scoped_ptr.h"
namespace LHNetworkLib { class LHHttp2; }
template LHNetworkLib::LHHttp2* boost::scoped_ptr<LHNetworkLib::LHHttp2>::get() const;