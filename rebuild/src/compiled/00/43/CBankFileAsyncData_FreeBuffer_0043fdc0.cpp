// Leaf: ?dtor_0043fdc0@T@@QAEXXZ
// Name: dtor_0043fdc0 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (dtor) says what the body does. descriptive_names.tsv basis generated:link-only:template=_Deque_base::~_Deque_base; later evidence replaces it.
//   The body is an instance of _Deque_base<T>::~_Deque_base (masked bytes equal to its named rows); T not determinable.
//   The class token T is a pre-existing stand-in, kept because renaming it would move other symbols.
// FreeBuffer — hand the buffer back to the owner, then release it through the engine
// free helper (0xbfea14). __fastcall this=ecx, no args. The second `this->m20` read is
// faithful: the member call may clear it.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#include "fable_string.h"
#define FABLE_RETAIL_CSUBTITLERENDERER_SETTEXTINFO
#include "engine/CSubtitleRenderer.h"
#include "stlport/fable_deque.h"

struct T : std::_Deque_base<CSubtitleRenderer::CSetTextInfo, std::allocator<CSubtitleRenderer::CSetTextInfo > > {
    void dtor_0043fdc0();
};

extern "C" void __cdecl free(void* block);   // 0x00BFEA14 (MSVCR71)

void T::dtor_0043fdc0()
{
    if (_M_map._M_data) {
        _M_destroy_nodes(_M_start._M_node, _M_finish._M_node + 1);
        if (_M_map._M_data) free(_M_map._M_data);
    }
}
