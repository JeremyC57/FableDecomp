// CInstanceStopChannel::CInstanceStopChannel() -- out-of-line copy of the inline constructor: the one-shot queue at +0, then the mailbox at +0x0C built from (this, 1)
// Leaf: ??0CInstanceStopChannel@@QAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3A780, 23 bytes, thiscall, plain `ret`.
// Identity: three facts give the class. The queue constructor 0x00C3A520 stores the vtable 0x012B54C4 of PKCOneShotQueue<CInstanceStopMessage>
//   (landed Take / Put). The mailbox is at +0x0C, where the landed destructor ~CInstanceStopChannel 0x00C39CE0 has it. The landed owner's constructor 0x00C39130 calls the same
//   pair of constructors at the offset where its destructor 0x00C38B20 calls 0x00C39CE0.
//   libpk has no PDB or RTTI; the class name is descriptive (landed with the destructor).
// Callees: 0x00C3A520, 0x00C39990, spelled as in 0x00C39130.
// Naming (GEN5, 2026-12-22, hand kit 3): the self was the stand-in ?Transfer@CThingNoiseDef@@QAIPAV1@PAVCPersistContext@@@Z.
// TU: the constructor of CActivationReceptor_00c38b20 0x00C39130 builds this part inline, so its unit emits the out-of-line copy as a pick-any COMDAT; the unit is included
//   with no code of its own (Option S), which gives this row the same selection as that copy (gate step 6b).
#include "../src/compiled/00/c3/CActivationReceptor00c38b20_CActivationReceptor00c38b20_00c39130.cpp"
