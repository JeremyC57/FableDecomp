// std::basic_string<char>::_M_range_initialize<char*>(char* f, char* l, const forward_iterator_tag&) -- STLport: allocate (l-f)+1 bytes, copy the range and NUL-terminate it
// Leaf: ??$_M_range_initialize@PAD@?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@std@@AAEXPAD0ABUforward_iterator_tag@1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00567D00, length 90 bytes (the int3 VC7.1 emits after the final noreturn
// call included), thiscall `ret 0Ch` (the empty forward-iterator tag is the 3rd argument).
// Callees: malloc @ 0x00BFEA0E (allocator::allocate), memmove @ 0x00BFEAE6 (__copy_trivial),
// _String_base::_M_throw_length_error() const @ 0x00565A30 (landed BasicStringRaise: puts("basic_string") + abort with
// exceptions off; called as a member, `mov ecx,edi`, noreturn: nothing follows the call).
// Identity: the narrow sibling of the landed std::basic_string<unsigned short>::_M_range_initialize 0x0099C670 (same
// STLport 4.x body with 1-byte elements: no `sar`, max_size 0xFFFFFFFE, 8-bit NUL). The 33 callers are the networking
// module's std::string users (Ego_r.pdb types them basic_string<char, char_traits<char>, allocator<char> >, e.g.
// ?toLowerCase@LHNetworkLib@@YI?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@ABV23@@Z) and the landed
// basic_string rows (operator+ 0x00569690 / 0x00841B70 / 0x00841C50, vector<string>::push_back 0x0056A2D0, ...), all of
// which already declare 0x00567D00 as _M_range_initialize. The STLport name is not in a PDB (they are Dinkumware builds).
// The earlier CNetString_Retail::RangeInitialize model and the manifest's "CTCElectrocutedEffect::InitFromStringRange"
// were descriptive / propagated labels.
// Instance: STLport 4.6 declares `template <class _ForwardIter> void _M_range_initialize(_ForwardIter, _ForwardIter,
// const forward_iterator_tag&)`, so each iterator type is its own retail body. This is the `<char*>` instance: the copy
// constructor passes `__s._M_start` (a `char*`; 0x00568CE0, 0x0055F090's result copy, 0x00569690 all call 0x00567D00) and
// the template range constructor from `&v[0]` (0x0055F090's local) does too, while `basic_string(const char*)` (0x00568440,
// 0x0055F1F0) reaches the byte-identical `<const char*>` instance 0x005672D0. Landed Explode 0x00560920 already binds
// `??$_M_range_initialize@PAD@...` here and 0x0083FCE0 binds both instances (`<PBD>` 0x005672D0, `<PAD>` 0x00567D00).
// Shape: STLport 4.x verbatim: _M_allocate_block(n + 1) (`n <= max_size() + 1 && n > 0`, else the length error; VC7.1
// keeps the never-true `cmp esi,-1 ; ja`), finish = uninitialized_copy(f, l, start) through __copy_trivial, then
// _M_construct_null(finish).
// Source: an explicit instance of the shared stlport/fable_string.h body (link-first, C_LHNET_2); the row-local string model is gone.
#include <string.h>
#pragma intrinsic(memcpy, strlen)
extern "C" void* __cdecl malloc(unsigned int);                 // 0x00BFEA0E
#include "stlport/fable_string.h"
#include "stlport/fable_string_bodies.h"

template void std::basic_string<char>::_M_range_initialize<char*>(char*, char*, const std::forward_iterator_tag&);
