// std::vector<pair<unsigned __int64, list<C2DLineF> > >::push_back(const value_type&) -- append a
// CNavigationLayer::SwitchableLineLists entry: copy-construct it in place at _M_finish when there is room (the pair's
// out-of-line copy constructor @ 0x00A825D0), else grow through _M_insert_overflow @ 0x00A84C20
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A84FB0, oracle length 59 bytes.
// Retail bytes:  push esi ; mov esi,ecx ; mov ecx,[esi+4] ; cmp ecx,[esi+8] ; je G ; test ecx,ecx ; je S ; mov eax,[esp+8] ; push eax ; call pair::pair(const pair&) ; S: add dword ptr [esi+4],0x10 ; pop esi ; ret 4 ; G: mov eax,[esp+8] ; push 1 ; push 1 ; lea edx,[esp+10h] ; push edx ; push eax ; push ecx ; mov ecx,esi ; call _M_insert_overflow ; pop esi ; ret 4
// STLport 4.6 `push_back`: `_Construct(_M_finish, x)` (placement new, hence the null test) and `++_M_finish`, else
// `_M_insert_overflow(_M_finish, x, _IsPODType(), 1, true)`; the empty __false_type temporary is homed in this function's
// dead argument slot, which is the address retail pushes (modelled with a user ctor: no zero-byte store).
// Element: pair<unsigned __int64, list<C2DLineF> > (16 bytes), the value_type of Ego_r.pdb CNavigationLayer::
//   SwitchableLineLists (CVectorMap<unsigned __int64, list<C2DLineF>, ...>, which derives from this vector); 0x00A825D0 is
//   that pair's copy constructor with the list copy inline and 0x00A84C20 the vector's _M_insert_overflow (agent422
//   NOTES / LESSONS). Was catalogued `_global::PushBack_CElement16_00a825d0_00a84fb0` (CRetailVector_CElement16 model).
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00a7a8d0/respell/00a84fb0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?push_back@?$vector@U?$pair@_KV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@std@@V?$allocator@U?$pair@_KV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@std@@@2@@std@@QAEXABU?$pair@_KV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@2@@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C2DLineF.h"

typedef std::list<C2DLineF> Lines;
typedef std::pair<unsigned __int64, Lines> Entry;
template void std::vector<Entry>::push_back(const Entry&);
