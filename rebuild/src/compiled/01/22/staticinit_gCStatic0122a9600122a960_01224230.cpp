// CTBaseSingleton<CCodeSectionManager>::`dynamic initializer for 'PClass'' -- the static's dynamic initializer: the inline default constructor's zero stores fold away (the static is
//   zero-initialised), so it only registers the atexit destructor 0x0122A960 with _atexit
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) @ 0x01224230, 12 bytes (push of the atexit destructor, call _atexit 0x004012BC, pop, ret).
// Option S owner (NF504, R502-7 (b)): VC7.1 emits a static's dynamic initializer (_$E1) and its atexit destructor (_$E2) only in
//   the TU that defines it, so this one definition produces both: 0x0122A960 (CTBaseSingleton<CCodeSectionManager>::`dynamic atexit destructor for 'PClass'') is graded as the thin row
//   01/22/global_Release013caa68_0122a960.cpp (it includes this file), and the datum is defined once.
// Identity: the retail atexit destructor names the static at 0x013CAA68; its spelling there is ?PClass@?$CTBaseSingleton@VCCodeSectionManager@@@@0V?$CCountedPointer@VCCodeSectionManager@@@@A (tracker PDB spelling at
//   that address; name sets: Ego_d carved). Ego_r.pdb: `dynamic initializer for` / `dynamic atexit destructor for`
//   'CTBaseSingleton<CCodeSectionManager>::PClass' in lib_code_section_manager.obj.
//   Was the stand-in CStatic_0122a960 / g_CStatic_0122a960_0122a960 (a descriptive static whose destructor was left undefined).
#include "engine/CTBaseSingleton.h"
class CCodeSectionManager;

template<class T> CCountedPointer<T> CTBaseSingleton<T>::PClass;
template CCountedPointer<CCodeSectionManager> CTBaseSingleton<CCodeSectionManager>::PClass;   // 0x013CAA68
