// std::__adjust_heap(NPlayerTargeting::CTargetPoint* first, int holeIndex, int len, NPlayerTargeting::CTargetPoint val, CThingCompare_BestForTargeting2 comp) -- STLport heap sift-down of the targeting candidates: walk the hole to a leaf along the child the targeting predicate ranks higher, then __push_heap val back up
// Leaf: ??$__adjust_heap@PAVCTargetPoint@NPlayerTargeting@@HV12@VCThingCompare_BestForTargeting2@@@std@@YIXPAVCTargetPoint@NPlayerTargeting@@HHV12@VCThingCompare_BestForTargeting2@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0080AD90, 429 bytes (+ int3 padding), `ret 54h` (__fastcall: first in ecx,
//   holeIndex in edx; len, the 0x1C-byte CTargetPoint and the 0x34-byte comparator by value on the stack).
// Callees: CThingCompare_BestForTargeting2::operator() @ 0x008098B0 (comp(first[second], first[second - 1])),
//   CBaseIntelligentPointer::GetPItem @ 0x00A01B50 / SetPItem @ 0x00A01B90 (the inline CTargetPoint assignment:
//   PThing, Index, TargetingPosition, FrameRejected), CBaseIntelligentPointer() @ 0x00A01B10 + the
//   CIntelligentPointer<CThing> vtable 0x01238C6C (the CTargetPoint copy built in __push_heap's argument slot, after
//   the comparator's implicit copy: twelve dwords, the CompareInXYPlane byte, EnemyPreferenceFactor), __push_heap @
//   0x0080A480 (same instantiation), ~CBaseIntelligentPointer @ 0x00A01C10 (val.PThing, called directly).
// Callers: __pop_heap 0x0080B210 and the make_heap / sort family of the targeting candidates (STLport, /Gr TU).
// Layout: Ego_r.pdb CThingCompare_BestForTargeting2 (0x34) and NPlayerTargeting::CTargetPoint (0x1C); the model of
//   the matched __pop_heap_aux 0x0080B430.
// Shape: STLport 4.6 `__adjust_heap`; topIndex homed in the `push ecx` slot; arguments right to left (comparator
//   copy first, then the value). Retail software-pipelines the comparator copy (two loads hoisted above `sub esp,34h`,
//   each next dword loaded before the previous store): VC7.1 only does that when it knows `__comp` is not captured
//   by the out-of-line comp(...) call that takes its address. Retail (whole-program view of 0x008098B0 and its
//   callees) knew; a declaration-only operator() makes `__comp` escaped (plain load/store
//   pairs). Hence the unit below, where the real body stands before this function.
// TU: Option S thin row: the unit of 0x008098B0 holds this function after the comparator, as in retail's tc_targeting_player.obj; without that body in sight it differs (429 bytes both).
#include "../src/compiled/00/80/CThingCompareBestForTargeting2_operator_008098b0.cpp"
