// CCreatureAction_NymphTeleportOutOfLimbo::CCreatureAction_NymphTeleportOutOfLimbo(const CCreatureAction_NymphTeleportOutOfLimbo&) -- copy constructor: CCombatActionBase copy @ 0x0062F3B0, own vtable, NewPos copied
// Leaf: ??0CCreatureAction_NymphTeleportOutOfLimbo@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008CAAD0, oracle length 63 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push edi ; mov edi,[other] ; push edi ; mov esi,ecx ; call CCombatActionBase::CCombatActionBase(const CCombatActionBase&) ; mov dword ptr [esi],offset CCreatureAction_NymphTeleportOutOfLimbo::`vftable' ; mov eax,[edi+0x114] ; mov [esi+0x114],eax ; mov eax,[edi+0x118] ; mov [esi+0x118],eax ; mov eax,[edi+0x11c] ; mov [esi+0x11c],eax ; pop edi ; mov eax,esi ; pop esi ; ret 4
// The copy constructor is written by the compiler (both PDBs): the base copy constructor @ 0x0062F3B0 runs through CCreatureAction_NymphTeleportLimboBase,
// this class's vtable (0x01282A04, rtti-vtables.tsv) is installed and the member NewPos (C3DVector, +0x114) is copied. One of 11 bodies of this shape.
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's whole list.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CCREATUREACTION_NYMPHTELEPORTLIMBOBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_NYMPHTELEPORTLIMBOBASE_CONSTRUCTORS
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_NymphTeleportOutOfLimbo.h"
namespace {
// Scaffolding, not retail: makes this object emit the compiler-written copy constructor as a pick-any copy; Clone 0x008CAAA0 calls it
// Internal to this file; never called.
inline void DefineConstructor(const CCreatureAction_NymphTeleportOutOfLimbo& a0) { CCreatureAction_NymphTeleportOutOfLimbo a1(a0); }   // Fidelity: scaffolding, not retail; unused: first use: normal inlining
#pragma inline_depth(0)
void* ReferenceConstructor(const CCreatureAction_NymphTeleportOutOfLimbo& a0) { return new CCreatureAction_NymphTeleportOutOfLimbo(a0); }   // Fidelity: scaffolding, not retail; unused: a call of the constructor, so that the compiler writes its copy
#pragma inline_depth()
}
