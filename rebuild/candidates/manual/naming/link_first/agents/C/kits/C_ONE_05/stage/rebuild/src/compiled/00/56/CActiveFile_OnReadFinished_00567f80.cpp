// CActiveFile::OnReadFinished @ 0x00567f80
// Leaf: ?dtor_00567f80@@YIXPAUCActiveFile@@@Z
// Name: dtor_00567f80 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (dtor) says what the body does. descriptive_names.tsv basis generated:link-only:template=_List_base::~_List_base; later evidence replaces it.
//   The body is an instance of _List_base<T>::~_List_base (masked bytes equal to its named rows); T not determinable.
#define FABLE_RETAIL_CTCHEROONLINESCOREBOARD_CCLANINFO_ONE
#include "engine/CTCHeroOnlineScoreboard.h"
namespace std { template <class T0> class allocator; }
namespace std { template <class T0, class T1> class _List_base; }
// The callee with its own name, declared without a layout; the calls below go to it through casts.
namespace std { template <> class _List_base<CTCHeroOnlineScoreboard::CClanInfo, std::allocator<CTCHeroOnlineScoreboard::CClanInfo> > { public: void clear(); }; }
struct CActiveFile { void* m0; };

extern "C" void __cdecl free(void* p);                 // 0x00BFEA14 MSVCR71 free (import thunk)

void __fastcall dtor_00567f80(CActiveFile* self)
{
    ((std::_List_base<CTCHeroOnlineScoreboard::CClanInfo, std::allocator<CTCHeroOnlineScoreboard::CClanInfo> >*)self)->clear();
    void* p = self->m0;
    if (p)
        free(p);
}