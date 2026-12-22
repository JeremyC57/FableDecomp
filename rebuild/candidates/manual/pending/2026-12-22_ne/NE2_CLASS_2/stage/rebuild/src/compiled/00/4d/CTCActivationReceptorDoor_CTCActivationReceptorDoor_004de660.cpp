// CTCActivationReceptorDoor::CTCActivationReceptorDoor(CThing*) -- base CTCActivationReceptorBase(argument) then this class's vtable
// Leaf: ??0CTCActivationReceptorDoor@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DE660, oracle length 24 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
// Naming (NF455/NF456, r454b, ruling r455c): the constructor takes `CThing&`, ??0CTCActivationReceptorDoor@@QAE@AAVCThing@@@Z as FableWin.pdb spells it (Ego_r inlines the
//   ctor; one-source:fablewin-pdb best guess, BEST_GUESS.tsv), was ??0CTCActivationReceptorDoor@@QAE@PAVCThing@@@Z; its sole retail caller, the factory 0x004E088E
//   ?Alloc@CTCActivationReceptorDoor@@SIPAVCTCBase@@AAVCThing@@@Z (both PDBs), passes its CThing& straight through. A reference passes the same pointer: object unchanged.
//
// Retail bytes:  push esi ; push dword ptr [esp+8] ; mov esi,ecx ; call CTCActivationReceptorBase::CTCActivationReceptorBase ; mov dword ptr [esi],offset CTCActivationReceptorDoor::`vftable' ; mov eax,esi ; pop esi ; ret 4
// One-argument constructor of a polymorphic class that only forwards the argument to its base
// constructor @ 0x007F7710; the compiler then stores this class's vtable (0x0124146C, named
// through rtti-vtables.tsv) and returns `this`. One of 68 bodies of this shape.
// Model: the shared engine/CTCActivationReceptorBase.h (opt-ins below); was a row-local copy of both classes.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_ACTIVATION_RECEPTOR_FRAME_PASS32
#define FABLE_RETAIL_CTCACTIVATIONRECEPTORBASE_CTOR_DTOR
#define FABLE_RETAIL_CTCACTIVATIONRECEPTORBASE_ONSERIALISE
#define FABLE_RETAIL_CTCACTIVATIONRECEPTORBASE_VSLOTS
#define FABLE_RETAIL_CTCACTIVATIONRECEPTOR_CHEST_DOOR
#include "engine/CTCActivationReceptorBase.h"
#pragma optimize("s", on)

CTCActivationReceptorDoor::CTCActivationReceptorDoor(CThing& thing)
    : CTCActivationReceptorBase(thing)
{
}
