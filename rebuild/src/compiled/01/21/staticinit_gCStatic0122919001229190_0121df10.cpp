// CTBaseSingleton<CEngineManager>::`dynamic initializer for 'PClass'' -- the static's dynamic initializer: the inline default constructor's zero stores fold away (the static is
//   zero-initialised), so it only registers the atexit destructor 0x01229190 with _atexit
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) @ 0x0121DF10, 12 bytes (push of the atexit destructor, call _atexit 0x004012BC, pop, ret).
// Option S owner (NF504, R502-7 (b)): VC7.1 emits a static's dynamic initializer (_$E1) and its atexit destructor (_$E2) only in
//   the TU that defines it, so this one definition produces both: 0x01229190 (CTBaseSingleton<CEngineManager>::`dynamic atexit destructor for 'PClass'') is graded as the thin row
//   01/22/global_Release013ba854_01229190.cpp (it includes this file), and the datum is defined once.
// Identity: the retail atexit destructor names the static at 0x013BA854; its spelling there is ?PClass@?$CTBaseSingleton@VCEngineManager@@@@0V?$CCountedPointer@VCEngineManager@@@@A (tracker PDB spelling at
//   that address; name sets: Ego_d carved). Ego_r.pdb: `dynamic initializer for` / `dynamic atexit destructor for`
//   'CTBaseSingleton<CEngineManager>::PClass' in engine_manager.obj.
//   Was the stand-in CStatic_01229190 / g_CStatic_01229190_01229190 (a descriptive static whose destructor was left undefined).
#include "engine/CTBaseSingleton.h"
class CEngineManager;

template<class T> CCountedPointer<T> CTBaseSingleton<T>::PClass;
template CCountedPointer<CEngineManager> CTBaseSingleton<CEngineManager>::PClass;   // 0x013BA854
