// CTBaseSingletonNoDefaultAlloc<CDriveManager>::`dynamic initializer for 'PClass'' -- the static's dynamic initializer: the inline default constructor's zero stores fold away (the static is
//   zero-initialised), so it only registers the atexit destructor 0x0122A830 with _atexit
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) @ 0x01224160, 12 bytes (push of the atexit destructor, call _atexit 0x004012BC, pop, ret).
// Option S owner (NF504, R502-7 (b)): VC7.1 emits a static's dynamic initializer (_$E1) and its atexit destructor (_$E2) only in
//   the TU that defines it, so this one definition produces both: 0x0122A830 (CTBaseSingletonNoDefaultAlloc<CDriveManager>::`dynamic atexit destructor for 'PClass'') is graded as the thin row
//   01/22/global_Release013caa28_0122a830.cpp (it includes this file), and the datum is defined once.
// Identity: the retail atexit destructor names the static at 0x013CAA28; its spelling there is ?PClass@?$CTBaseSingletonNoDefaultAlloc@VCDriveManager@@@@0V?$CCountedPointer@VCDriveManager@@@@A (tracker PDB spelling at
//   that address; name sets: Ego_d carved). Ego_r.pdb: `dynamic initializer for` / `dynamic atexit destructor for`
//   'CTBaseSingletonNoDefaultAlloc<CDriveManager>::PClass' in lib_drive_manager.obj.
//   Was the stand-in CStatic_0122a830 / g_CStatic_0122a830_0122a830 (a descriptive static whose destructor was left undefined).
#include "engine/CTBaseSingletonNoDefaultAlloc.h"
class CDriveManager;

template<class T> CCountedPointer<T> CTBaseSingletonNoDefaultAlloc<T>::PClass;
template CCountedPointer<CDriveManager> CTBaseSingletonNoDefaultAlloc<CDriveManager>::PClass;   // 0x013CAA28
