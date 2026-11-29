// CTBaseSingletonNoDefaultAlloc<CPlayerGui>::`dynamic initializer for 'PClass'' -- the static's dynamic initializer: the inline default constructor's zero stores fold away (the static is
//   zero-initialised), so it only registers the atexit destructor 0x01228B30 with _atexit
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) @ 0x0121A350, 12 bytes (push of the atexit destructor, call _atexit 0x004012BC, pop, ret).
// Option S owner (NF504, R502-7 (b)): VC7.1 emits a static's dynamic initializer (_$E1) and its atexit destructor (_$E2) only in
//   the TU that defines it, so this one definition produces both: 0x01228B30 (CTBaseSingletonNoDefaultAlloc<CPlayerGui>::`dynamic atexit destructor for 'PClass'') is graded as the thin row
//   01/22/global_Release013b8790_01228b30.cpp (it includes this file), and the datum is defined once.
// Identity: the retail atexit destructor names the static at 0x013B8790; its spelling there is ?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A (tracker PDB spelling at
//   that address; name sets: Ego_d carved). Ego_r.pdb: `dynamic initializer for` / `dynamic atexit destructor for`
//   'CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass' in player_gui.obj.
//   Was the stand-in CStatic_01228b30 / g_CStatic_01228b30_01228b30 (a descriptive static whose destructor was left undefined).
#include "engine/CTBaseSingletonNoDefaultAlloc.h"
class CPlayerGui;

template<class T> CCountedPointer<T> CTBaseSingletonNoDefaultAlloc<T>::PClass;
template CCountedPointer<CPlayerGui> CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass;   // 0x013B8790
