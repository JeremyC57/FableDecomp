#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_MOVEMENT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CThing.h"
#include "engine/NThingShot_CTCShotDefinitionBase.h"
class C3DVector; class CCharString; class CThing; enum ECollideType; enum EHeroExperienceStatCategory;
#pragma optimize("s",on)
// NThingShot::CTCShotDefinitionFireballSpell::CTCShotDefinitionFireballSpell(CThing*) -- base CTCShotDefinitionProjectile(argument) then this class's vtable
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DCAE9, oracle length 24 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push dword ptr [esp+8] ; mov esi,ecx ; call CTCShotDefinitionProjectile::CTCShotDefinitionProjectile ; mov dword ptr [esi],offset CTCShotDefinitionFireballSpell::`vftable' ; mov eax,esi ; pop esi ; ret 4
// One-argument constructor of a polymorphic class that only forwards the argument to its base
// constructor @ 0x004DC991; the compiler then stores this class's vtable (0x01241064, named
// through rtti-vtables.tsv) and returns `this`. One of 68 bodies of this shape.
class CThing;

namespace NThingShot {
struct CTCShotDefinitionProjectile : public NThingShot::CTCShotDefinitionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCharString GetClassTypeName() const;
protected:
    virtual void InitMovement();
    virtual void UpdateMovement();
public:
    CTCShotDefinitionProjectile(CThing* argument);            // 0x004DC991
};

struct CTCShotDefinitionFireballSpell : CTCShotDefinitionProjectile {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCShotDefinitionFireballSpell();
    virtual bool GetStatToModifyOnHit(EHeroExperienceStatCategory &);
protected:
    virtual void OnCollision(ECollideType, const C3DVector &, const C3DVector &, CThing *);
public:
    CTCShotDefinitionFireballSpell(CThing* argument);
};

CTCShotDefinitionFireballSpell::CTCShotDefinitionFireballSpell(CThing* argument)
    : CTCShotDefinitionProjectile(argument)
{
}
}
