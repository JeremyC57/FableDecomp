#ifndef FABLE_STLPORT_THING_BITSET_H
#define FABLE_STLPORT_THING_BITSET_H
#include "stlport/fable_containers.h"

#ifdef FABLE_RETAIL_STLP_THING_BITSET_SPEED_OWNER_PASS26
// The direct bitset<274>::test at 00410DE0 matches the original speed-built STLport body.
// Include before CThing and before the caller's row-head optimization.
template<> inline bool std::bitset<274>::test(size_t n) const
{
    if (n >= 274)
        std::__stl_throw_out_of_range("bitset");
    return _Unchecked_test(n);
}
#endif
#ifdef FABLE_RETAIL_STLP_THING_BITSET_TEST_SPEED_LATE_P50
// park50 opt-in (P50AUDIT, 2026-12-03, row 0x0064A9C8 NPlayerGui::CDrawGuildSeal::DisplayNextMessage, a size-optimised TU that calls
// std::bitset<274>::test out of line). Needs FABLE_RETAIL_STLP_BITSET_TEST_DECL (test declared only in the class) and must be the
// row's LAST include, after every header that uses test (VC7.1 accepts this explicit specialization after those uses because the
// member was only declared). Fidelity: scaffolding, not retail. The specialization's pick-any COMDAT is retail's out-of-line owner
// 0x00410DE0 (63 bytes; catalog flags /O2 /Oy /W3, no pragma: the command-line speed mode), so it is compiled in that mode here
// (EXTRA_RULES 2026-11-20 size-pragma scaffolding; condition 2 by the p25 clause: the pragma restores the owner's command-line mode).
// Being last, the block leaves every earlier header's inline untouched: they keep the TU's final optimize state, which the row sets
// after this include (CThing::HasTC then expands test as at 0x004118C0). `#pragma optimize("", on)` below returns to the command-line
// settings (VC7.1 has no push / pop for optimize): the row sets its own size pragmas after this include, never before it (nf189).
#ifndef FABLE_RETAIL_STLP_BITSET_TEST_DECL
#error FABLE_RETAIL_STLP_THING_BITSET_TEST_SPEED_LATE_P50 specializes the declared-only bitset<274>::test (FABLE_RETAIL_STLP_BITSET_TEST_DECL)
#endif
#pragma optimize("s", off)
#pragma optimize("ty", on)
template<> inline bool std::bitset<274>::test(size_t n) const
{
    if (n >= 274)
        std::__stl_throw_out_of_range("bitset");
    return _Unchecked_test(n);
}
#pragma optimize("", on)
#endif
#endif
