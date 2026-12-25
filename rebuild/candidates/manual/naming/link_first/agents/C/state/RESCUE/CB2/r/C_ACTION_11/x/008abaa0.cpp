// CPhysicsMeshInfo_Derived_008abaa0::~CPhysicsMeshInfo_Derived_008abaa0() -- releases the CCountedPointer member at +0xa8 (count block destroy + delete at zero, fields nulled), then CPhysicsMeshInfo::~CPhysicsMeshInfo by tail call
// Leaf: ??1CCreatureAction_SitDown@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008ABAA0, oracle length 75 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; mov eax,[esi+0xac] ; test eax,eax ; je N ; dec dword ptr [eax] ; mov eax,[esi+0xac] ; cmp dword ptr [eax],0 ; jne N ; mov ecx,[eax+8] ; call [eax+4] ; mov eax,[esi+0xac] ; push eax ; call operator delete ; add esp,4 ; N: mov dword ptr [esi+0xa8],0 ; mov dword ptr [esi+0xac],0 ; mov ecx,esi ; pop esi ; jmp CPhysicsMeshInfo::~CPhysicsMeshInfo
// Implicit/empty destructor: the CCountedPointer member at +0xa8 is released inline (decrement
// the block's count, at zero call its destroy function with the object in ecx and delete the
// block through the flag-tested operator delete @ 0x00BFE9BC, then null both fields), and
// the base class destructor @ 0x00693EF0 runs by tail call. The manifest label is propagated.
// One of 12 bodies of this shape.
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
#define FABLE_RETAIL_CTHINGCREATUREBASE_ANIMFILTER
#define FABLE_RETAIL_CCREATUREACTION_SITDOWN
#define FABLE_RETAIL_CCREATUREACTION_SITDOWN_RTTI_DECLS
#define FABLE_RETAIL_CCREATUREACTION_SITDOWN_IMPLICIT_DTOR
#define FABLE_RETAIL_VT_CCREATUREACTION_SITDOWN
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_SitDown.h"

namespace {
void ReferenceDestructor(CCreatureAction_SitDown& action) { action.CCreatureAction_SitDown::~CCreatureAction_SitDown(); }   // emits the implicit destructor; not a function of Fable.exe
}
