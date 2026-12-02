// std::uninitialized_fill_n(CIDrawEnvironmentParams::CThemeChannel* first, unsigned int n, CIDrawEnvironmentParams::CThemeChannel const& x) -- STLport 4.6 _uninitialized.h three-argument front end: copy-construct n theme channels into raw storage, return first + n
// Leaf: ??$uninitialized_fill_n@PAUCThemeChannel@CIDrawEnvironmentParams@@IU12@@std@@YIPAUCThemeChannel@CIDrawEnvironmentParams@@PAU12@IABU12@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006B6590, 45 bytes (+ int3 padding), /Gr `__fastcall` TU (first ecx, n edx, &x on the stack), `ret 4`.
// Callers: one site, 0x006B6BF7 (the vector<CIDrawEnvironmentParams::CThemeChannel> fill/resize helper, 0x006B6B30).
// Callees: CIDrawEnvironmentParams::CThemeChannel::CThemeChannel(const CThemeChannel&) @ 0x006B6010 (out of line; Ego_r.pdb
//   ??0CThemeChannel@CIDrawEnvironmentParams@@QAE@ABU01@@Z, the 0x1F0-byte copy constructor the landed 0x006B6500 uninitialized_copy
//   calls).
// Shape: the top-level `uninitialized_fill_n(first, n, x)` with `__uninitialized_fill_n(.., __false_type())` expanded in place
//   (FABLE_RETAIL_STLP_UNINIT_FILL_N_FORCEINLINE, GOTCHAS 00440180/007688b0): first ecx -> esi as `cur`, n edx -> edi counted down,
//   &x loaded once into ebx, placement-new null test, the advanced pointer returned.
// Identity (wfr3 C23): the element is the nested CIDrawEnvironmentParams::CThemeChannel (Ego_r.pdb nests CThemeChannel in
//   CIDrawEnvironmentParams: ctor / copy ctor / dtor, vector and allocator instances), as the landed siblings 0x006B6500
//   (__uninitialized_copy) and 0x006B6010 (copy constructor) spell it; the body is the shared STLport model
//   rebuild/include/stlport/fable_containers.h, explicitly instantiated over it.
#define FABLE_RETAIL_STLP_UNINIT_FILL_N_FORCEINLINE
#include "stlport/fable_containers.h"
struct CIDrawEnvironmentParams {
public:
struct CThemeChannel {                                  // 496 bytes (0x1F0)
    unsigned char _body[0x1f0];
    CThemeChannel(const CThemeChannel& other);          // 0x006B6010
};
};
template CIDrawEnvironmentParams::CThemeChannel* std::uninitialized_fill_n<CIDrawEnvironmentParams::CThemeChannel*,unsigned int,CIDrawEnvironmentParams::CThemeChannel >(CIDrawEnvironmentParams::CThemeChannel*, unsigned int, CIDrawEnvironmentParams::CThemeChannel const&);
