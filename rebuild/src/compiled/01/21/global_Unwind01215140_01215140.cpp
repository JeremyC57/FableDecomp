// EH unwind funclet @ 0x01215140 of CSalPlatform::CreateSwDirectSound (parent @ 0x00C3EC80): VC7.1 emits the
// unwind funclets and the __ehhandler thunk of an EH-framed function as one block after the function;
// the linker placed Fable's blocks at 0x0121xxxx. This funclet is 11 bytes at +0x0 of the parent's
// block and is produced by the parent's translation unit, included below (no code of its own).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01215140, oracle length 11 bytes.
// Grade: landed -- byte-exact (the parent's object, funclet block offset 0x0) and the parent's
//        behaviour test PASS under the Linux lane (Wine + DDK 13.10.4035 cl.exe).
// Parent self (NFB35 run csd): ?CreateSwDirectSound@CSalPlatform@@AAE_NPBUCPLATFORMDESC@@@Z (was ?InitializeAnimationGroup@CAnimationOwner_00c3ec80@@QAE_NPBUSGroupDesc_00c3ec80@@@Z).
#include "../src/compiled/00/c3/unattributed_CAnimationOwnerInitializeAnimationGroup00c3ec80_00c3ec80.cpp"
