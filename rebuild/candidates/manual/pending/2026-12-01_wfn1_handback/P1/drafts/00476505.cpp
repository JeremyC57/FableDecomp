#pragma optimize("s",on)
// Genuine-C++ reconstruction of retail 0x0047a6e7
// _Fill_n<unsigned_long*, unsigned_int, unsigned_long>  (leading real function)
//
// The manifest slice (86 bytes) OVER-CAPTURES. The real _Fill_n is only the
// first 0x26 bytes (offsets 0x00-0x25, ending `ret 4`). It is followed by 3
// int3 alignment fillers (0x26-0x28) and then a SEPARATE, unrelated function
// (0x29-0x55, a 3-member ctor ending `ret 0xc`). We reconstruct ONLY the
// leading _Fill_n; real_len = 0x26 = 38.
//
// This is the same MSVC7.1 std::_Fill_n idiom already landed byte-exact for the
// sibling 0x0047b630 (see rebuild/src/compiled/00/47/
// global_Fillnunsignedlongunsignedintunsignedlong_0047b630.cpp), differing only
// in the element type: here sizeof(Elem)==0x50 (stride `add esi,0x50`) and the
// fill value is a plain `unsigned long` scalar passed by value, assigned into
// each element through an out-of-line member operator= (an out-of-line
// __fastcall call: `mov ecx,element; push value; call`).
//
// Retail body (offsets 0x00-0x25):
//   this/dest in ecx (esi), count in edx (edi), value = one stack arg [esp+4].
//   entry guard: `test edx,edx; jbe done`  <= `count > 0` on UNSIGNED count
//     (byte 0x5 is 76=jbe, exactly what `> 0` unsigned emits; `!= 0` would give
//     74=je). Inner `if (dest)` => `test esi,esi; je skip`. Per element, if the
//   element ptr is non-null, invoke Elem::operator=(value) (out-of-line member
//   => __fastcall: push value, ecx=element, call). Advance by sizeof(Elem)=0x50.
//   Return the one-past-the-end destination pointer in eax; `ret 4` (one arg).
//
// The call target (rel32) is relocation-masked in parity, so operator= is left
// out-of-line (declared, not defined) to force the __fastcall call instruction.

// wfn1 WN1A (2026-12-01): the element is engine/CQuickAccessItemButtonGuiDef.h's class (0x50 bytes, asserted) and the per-element call is
//   its out-of-line copy constructor 0x0046EE2D, Ego_r.pdb / FableWin.pdb ??0CQuickAccessItemButtonGuiDef@@QAE@ABV0@@Z (header-lane opt-in
//   FABLE_RETAIL_CQUICKACCESSITEMBUTTONGUIDEF_COPYCTOR; was the stand-in ??4Elem@@QAEAAU0@K@Z over a local Elem). The fill value is the
//   const reference STLport's uninitialized_fill_n takes (the same pushed pointer); the placement new's null test is retail's
//   `test esi,esi ; je`. The self (extern "C") is unchanged.
#include <new>
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CQUICKACCESSITEMBUTTONGUIDEF_COPYCTOR
#include "engine/CQuickAccessItemButtonGuiDef.h"

extern "C" CQuickAccessItemButtonGuiDef* __fastcall
Fill_n_0047a6e7(CQuickAccessItemButtonGuiDef* _dest, unsigned int _count, const CQuickAccessItemButtonGuiDef& _value)
{
    // `_count > 0` (unsigned) yields the retail entry guard `test edx,edx; jbe` (byte 0x5 == 76=jbe), not the `74=je` that
    // `_count != 0` would emit.
    for (; _count > 0; --_count)
    {
        if (_dest)
            new (_dest) CQuickAccessItemButtonGuiDef(_value);   // out-of-line copy constructor 0x0046EE2D (__thiscall)
        ++_dest;                                                 // += sizeof(CQuickAccessItemButtonGuiDef) == 0x50
    }
    return _dest;
}