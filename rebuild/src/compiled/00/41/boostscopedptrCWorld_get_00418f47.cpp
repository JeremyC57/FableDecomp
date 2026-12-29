// boost::scoped_ptr<CWorld>::get() const -- returns the held pointer (`mov eax,[ecx] ; ret`).
// Leaf: ?get@?$scoped_ptr@VCWorld@@@boost@@QBEPAVCWorld@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00418F47, 3 bytes.
// Referenced only by address: CMainGameComponent::Shutdown 0x004175E5 tests its scoped_ptr with Boost 1.30's safe-bool idiom
//   (`neg ; sbb ; test edx,offset get`), so the image needs the out-of-line instance although nothing calls it.
//   tools/function_partition.py takes only push / mov immediates as code pointers and listed it as unreferenced.
// Name: Ego_r.pdb CMainGameComponent +0x24 is scoped_ptr<CWorld> PWorld; FableWin.pdb ??B?$scoped_ptr@VCWorld@@@boost@@ (operator bool).
// Size mode: 0x00418F47 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_SCOPED_PTR
#include "boost/scoped_ptr.h"
class CWorld;
template CWorld* boost::scoped_ptr<CWorld>::get() const;