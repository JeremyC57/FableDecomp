// `dynamic atexit destructor for 'NAnimationEvents::PSoundEventManager'' (0x013BABBC) -- destroys the static at exit
// Leaf: _$E2
// Retail: Fable.exe (TLC, VC7.1) function @ 0x012295A0, 57 bytes.
// Name: Ego_r.pdb animation_event_manager.obj and FableWin.pdb have `dynamic atexit destructor for 'PSoundEventManager''; second source: the landed 0x006F90C0 GetSoundEventManager reads it (kit E4_STATICS_1).
// Shape: the variable is defined in the row of its initializer 0x0121E450; the compiler writes both functions from that definition.
#include "../src/compiled/01/21/staticinit_gCStatic012295a0012295a0_0121e450.cpp"
