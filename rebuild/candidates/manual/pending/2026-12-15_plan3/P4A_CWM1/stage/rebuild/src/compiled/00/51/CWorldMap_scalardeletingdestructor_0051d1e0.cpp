// CWorldMap::`scalar deleting destructor' (??_G) -- ~CWorldMap 0x00506940, then operator delete 0x00BFE9BC when bit 0 of the flags is set; returns `this`
// Leaf: ??_GCWorldMap@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0051D1E0, 30 bytes: slot 0 of CWorldMap's primary vftable 0x01244AEC (rtti-vtables.tsv); the
//   CIDrawWorldMap adjustor 0x0051CDF0 (`sub ecx,4 ; jmp 0x0051D1E0`) is slot 11 of 0x01244AB4.
// Name fix (P4A round 24, CWorldMap unit): was the free __fastcall stand-in ?CWorldMap_scalar_deleting_destructor@@YIPAXPAVCWorldMap@@HI@Z over a
//   local CWorldMap with a CWorldMap_dtor helper. FableWin.pdb carries ??_GCWorldMap@@UAEPAXI@Z (one PDB name set, used as proven); the retail
//   RTTI vftable placement is the second source; the scalar body (no vector-delete path) makes it ??_G.
// Thin row of the constructor row 0x005066E0 (Option S): that TU emits ??_7CWorldMap and this ??_G (measured BYTES EQ to the retail 30 bytes, the
//   ~CWorldMap call bound to ??1CWorldMap@@UAE@XZ 0x00506940).
// Pick-any (EXTRA_RULES 2026-11-24, extended to respells by the 2026-12-15 ruling Q1): as a thin row this object also carries the unit's two
//   unreferenced NEQ copies std::map<CCharString,long>::map (0x00430345, 54 v 25 B) and vector<CWorldMap::CPlayerPositionInfo>::vector(unsigned)
//   (0x00515720, 114 v 105 B). Neither is called by this leaf. Both are object-identical (comdat_cmp) to the copies landed 0x005066E0's HEAD object
//   already emits (PK_DEBT.tsv). A copy-EQ text would change the parent TU 0x005066E0, not this row.
#include "../src/compiled/00/50/CWorldMap_CWorldMap_005066e0.cpp"
