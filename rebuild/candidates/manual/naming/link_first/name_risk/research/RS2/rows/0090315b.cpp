// CAIStateGroup_CreatureTakeCover::CAIStateGroup_CreatureTakeCover() -- base CAIStateGroup_CreatureUseCoverBase() then this class's vtable
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0090315B, oracle length 18 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; call CAIStateGroup_CreatureUseCoverBase::CAIStateGroup_CreatureUseCoverBase ; mov dword ptr [esi],offset CAIStateGroup_CreatureTakeCover::`vftable' ; mov eax,esi ; pop esi ; ret
// Default constructor of a polymorphic class with no members of its own to initialise: the base
// constructor @ 0x00902FB9 runs, then the compiler stores this class's vtable (0x0128D54C
// -- named through rebuild/manifest/rtti-vtables.tsv) and returns `this`. One of 265
// bodies of this shape.

#define FABLE_RETAIL_CAISTATEGROUP_CREATUREUSECOVERBASE_CTOR_DECL
#define FABLE_RETAIL_CAISTATEGROUP_CREATUREUSECOVERBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_VIRTUAL_MODEL
#include "engine/CAIStateGroup_CreatureUseCoverBase.h"
#include "stlport/fable_containers.h"
class CThing; class CThingAICreature; class CWorld; enum EAIStateGroupType;
struct CAIStateGroup_CreatureTakeCover : CAIStateGroup_CreatureUseCoverBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual bool IsCombatStateGroup() const;
    virtual void InitStateGroup(const CWorld &, CThingAICreature &);
    virtual bool IsRunnableLeaf();
    virtual void Update();
    virtual bool IsRequireDirectAwarenessOfThing() const;
    virtual EAIStateGroupType GetStateGroupType() const;
protected:
    virtual void ProcessCoverThingList(std::vector<CThing *,std::allocator<CThing *> > &);
public:
    CAIStateGroup_CreatureTakeCover();
};

CAIStateGroup_CreatureTakeCover::CAIStateGroup_CreatureTakeCover()
    : CAIStateGroup_CreatureUseCoverBase()
{
}