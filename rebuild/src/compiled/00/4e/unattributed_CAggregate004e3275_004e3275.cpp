// CTCIdleScheduler::~CTCIdleScheduler() -- the implicit (compiler-generated, virtual) destructor: IdleStatesWeight's tree (+0x18) and
//   IdleStates' tree (+0x0C) destroyed out of line, then a tail jump to ~CTCBase
// Leaf: ??1CTCIdleScheduler@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E3275, 27 bytes; no vtable store (an implicit destructor's). Only caller: the scalar deleting
//   destructor 0x004E3259 (slot 0 of vtable 0x012426C4).
// Name: Ego_r.pdb (0x005033CC, tc_register.obj) / FableWin.pdb ??1CTCIdleScheduler@@UAE@XZ; both PDBs' type records mark it `public
//   virtual compiler-generated`. Was the made-up ??1CAggregate_004e3275@@QAE@XZ over a stand-in aggregate (binding the trees as
//   ??1CMember_004dd52b@@QAE@XZ / ??1CMember_004dd56c@@QAE@XZ).
// Callees: ~_Rb_tree<EIdleStateGroup,pair<const EIdleStateGroup,long>,...> 0x004DD52B, ~_Rb_tree<EIdleStateGroup,pair<const
//   EIdleStateGroup,CAIStateGroupBase*>,...> 0x004DD56C (both respelt in this run), ??1CTCBase@@UAE@XZ 0x00686830 (tail).
// TU: VC7.1 emits the implicit destructor as a pick-any COMDAT beside the vtable, in the TU that defines the constructor; the ctor row
//   0x004E1537 (engine/CTCIdleScheduler.h, FABLE_RETAIL_CTCIDLESCHEDULER_IMPLICIT_DTOR) is that TU, included below with no code of its own
//   (the 0x00594CD2 thin-row pattern). Retail's 0x004DD52B / 0x004DD56C calls are the maps' implicit destructors with the tree's inlined.
#include "../src/compiled/00/4e/CTCIdleScheduler_CTCIdleScheduler_004e1537.cpp"
