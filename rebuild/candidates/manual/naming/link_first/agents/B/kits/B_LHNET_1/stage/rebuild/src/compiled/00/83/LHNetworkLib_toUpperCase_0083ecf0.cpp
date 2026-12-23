// LHNetworkLib::toUpperCase(const string& text) -- an upper-cased copy of an STLport string: toupper on every character pushed into a fresh string, returned by value
// Leaf: ?toUpperCase@LHNetworkLib@@YI?AV?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@std@@ABV23@@Z
// Flags: /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x0083ECF0, 281 bytes, __fastcall (hidden result in ecx, the text in edx), `ret`.
// Identity: Ego_r.pdb ?toUpperCase@LHNetworkLib@@YI?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@ABV23@@Z
//   (the debug build's 0x0084E490, between toLowerCase and StartsWith); TLC's toLowerCase is 0x0083EBD0 (tolower) and
//   StartsWith 0x0083EE10 (landed). No direct callers in TLC. The catalog's "CTCElectrocutedEffect_Init" is a label
//   propagated across an identical-size neighbour.
// Callees: malloc 0x00BFEA0E, toupper 0x00BFED16 (MSVCR71), basic_string<char>::reserve(size_type) 0x00777DB0,
//   memmove 0x00BFEAE6 (the copy's __copy_trivial), free 0x00BFEA14, _String_base::_M_throw_length_error 0x00565A30
//   (noreturn; reached by a `jmp`).
// Shape: STLport 4.6 verbatim: the default constructor allocates the 8-byte _DEFAULT_SIZE block and terminates it; the
//   length is read once into an int (signed `jle`/`jl`); `result += (char)toupper(text[i])` is push_back inline (the
//   `(max)(size(), 1)` growth through reserve when finish + 1 hits the end, then the terminator before the character);
//   `return result;` copy-constructs the return value inline (_M_range_initialize: _M_allocate_block(n + 1) with the
//   length-error arm, the __copy_trivial memmove, the terminator) and frees the local's block.
//   The reserve body is in the TU (stlport/fable_string_bodies.h); with a declaration only the frame is 0x18 and esi is zeroed.
// B_LHNET_1 (2026-12-23): Ego_r.pdb and FableWin.pdb have this function in LHHttp.obj, the object of toLowerCase (0x0083EBD0). Its body is in that file; the row is that file. Bytes unchanged.
#include "../src/compiled/00/83/LHNetworkLib_toLowerCase_0083ebd0.cpp"
