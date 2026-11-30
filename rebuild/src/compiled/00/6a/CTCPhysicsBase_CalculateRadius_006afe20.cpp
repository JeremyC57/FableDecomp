// CTCPhysicsBase::CalculateRadius() const
// Leaf: ?CalculateRadius@CTCPhysicsBase@@IBEMXZ
// NF547 (2026-11-30; NF545 lead, item 1, port_onto_header R522-7): was ?CalculateRadius@CTCPhysicsBase_Methods@@QAEMXZ (a row-local
//   `_Methods` carrier, a 94-slot row-local virtual view for slot 93 and row-local def / shape views); now the protected const member
//   of engine/CTCPhysicsBase.h (FABLE_RETAIL_CTCPHYSICSBASE_CALCULATERADIUS, the declaration the landed caller 0x00724630 uses; the
//   _COLLISION_RESPONSE typed PhysicsDef of the landed 0x006AFE60): GetPhysicsMeshInfo() (slot 93, +0x174) returns the
//   CThingPhysicsMeshInfo whose BoundingCircleRadius +0x18 wins, else half the CPhysicsDef Diameter +0x28. Ego_r.pdb / FableWin.pdb
//   ?CalculateRadius@CTCPhysicsBase@@IBEMXZ; 0x006B0780 OnCreate expands its own row-local inline copy.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006AFE20, oracle length 46 bytes.
// Grade: landed -- byte-exact (MATCH/RELOCATION_MATCH) and behaviour PASS under the Linux lane
//        (Wine + DDK 13.10.4035 cl.exe, 2026-10-13); the lander's winning pragma, if any, heads the file.
//
// Retail bytes:  push esi ; mov esi,ecx ; mov eax,[esi] ; call [eax+174h] ; test eax,eax ; je D ; fld [eax+18h] ; pop esi ; ret ; D: mov esi,[esi+38h] ; test esi,esi ; je U ; fld [esi+28h] ; pop esi ; fmul [__real@0.5] ; ret ; U: fld [__real@1.0] ; pop esi ; ret
// engine/CTCPhysicsBase.h (PDB): +0x38 PhysicsDef_Object (CDefPointer<CPhysicsDef>). Virtual slot
// 93 (+0x174) yields the collision shape when one exists, whose radius (+0x18) wins; otherwise half
// of the physics def's size (+0x28 of CPhysicsDef, constant 0.5 at 0x0122F59C); with no def the
// radius defaults to 1.0 (0x0122DED8).
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_COLLISION_RESPONSE
#define FABLE_RETAIL_CTCPHYSICSBASE_CALCULATERADIUS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTHINGPHYSICSMESHINFO
#include "engine/CTCPhysicsBase.h"
#include "engine/CThingPhysicsMeshInfo.h"

float CTCPhysicsBase::CalculateRadius() const
{
    const CThingPhysicsMeshInfo* mesh = GetPhysicsMeshInfo();
    if (mesh)
        return mesh->BoundingCircleRadius;
    if (!PhysicsDef.IsNull())
        return PhysicsDef->Diameter * 0.5f;
    return 1.0f;
}
