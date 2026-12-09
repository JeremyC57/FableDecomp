// CSalOutputDs::`scalar deleting destructor' -- slot 0 of the vftable 0x012B8DF8: ??1CSalOutputDs 0x00C57310, then _CodaFree when bit 0 of the flag is set.
// Leaf: ??_GCSalOutputDs@@UAEPAXI@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C573C0, 30 bytes, thiscall `ret 4`.
// Name: the compiler-generated deleting destructor in slot 0 of ??_7CSalOutputDs@@6B@ (its only retail reference). GameCODA SDK 2.10 SalOutputDs.obj has
//   ??_GCSalOutputDs@@UAEPAXI@Z as 69 bytes with the destructor expanded; retail calls the out-of-line destructor. Was the stand-in free function
//   ?CDisplayManager_scalar_deleting_destructor@@YIPAXPAVCDisplayManager@@HI@Z (no self_symbols line at HEAD).
// A compiler-generated member has no source of its own: it is produced by a translation unit that stores the vftable and does not define the destructor,
//   the constructor's (0x00C572F0), included below. (The destructor's own unit would also emit it, but under /EHsc; this row's catalog flags are none.)
#include "../src/compiled/00/c5/CGroupA00c3ec80_CGroupA00c3ec80_00c572f0.cpp"
