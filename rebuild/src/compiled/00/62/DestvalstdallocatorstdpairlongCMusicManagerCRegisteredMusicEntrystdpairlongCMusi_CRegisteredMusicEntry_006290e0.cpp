// CCreatureAction_UseObject::~CCreatureAction_UseObject() -- the implicit destructor's own COMDAT: destroy PUsedThing (+0xA8,
// CIntelligentPointer<CThing>: ~CBaseIntelligentPointer 0x00A01C10), then ~CCreatureActionBase 0x00693EF0 by tail call (no vptr store)
// Leaf: ??1CCreatureAction_UseObject@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006290E0, 22 bytes. Catalog name (wrong, label propagated): std::_Dest_val<...CMusicManager...>.
// Name: FableWin.pdb name set (one PDB; Ego_r.pdb + FableWin.pdb type records mark the destructor `public virtual compiler-generated`);
//   reloc_bindings binds this spelling at 0x006290E0 (witness 0x0093EA90). Agent DEF8 (2026-12-06, PRIORITY def9): respelt from the
//   stand-in ?DestroyMembers@CCreatureAction_006290e0@@QAEXXZ (local 0xa8-byte base model) onto the shared engine/CCreatureAction_UseObject.h
//   with its existing FABLE_RETAIL_CCREATUREACTION_USEOBJECT_IMPLICIT_DTOR opt-in (R1: no user-declared destructor, as row 0x00940960).
// Shape: no vtable store, VC7.1's implicit destructor (GOTCHAS 73); DestroyOne (a destruction by name, ungraded) makes VC7.1 emit the
//   out-of-line implicit ??1 (precedent: landed 0x0048C950 ~CCreatureAction_SheatheItemToInventory).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTION_USEOBJECT
#define FABLE_RETAIL_CCREATUREACTION_USEOBJECT_IMPLICIT_DTOR
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CRightHandedSet.h"
#include "engine/CCreatureAction_UseObject.h"
// Emission helper: destroying the object by name is what makes VC7.1 emit the out-of-line implicit ??1.
void DestroyOne(CCreatureAction_UseObject* object)
{
    object->CCreatureAction_UseObject::~CCreatureAction_UseObject();
}
