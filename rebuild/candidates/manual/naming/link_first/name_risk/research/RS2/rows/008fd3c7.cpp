// CAIStateGroup_MinionGossip::CAIStateGroup_MinionGossip() -- base CAIStateGroupBase() then this class's vtable
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008FD3C7, oracle length 18 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; call CAIStateGroupBase::CAIStateGroupBase ; mov dword ptr [esi],offset CAIStateGroup_MinionGossip::`vftable' ; mov eax,esi ; pop esi ; ret
// Default constructor of a polymorphic class with no members of its own to initialise: the base
// constructor @ 0x008FD255 runs, then the compiler stores this class's vtable (0x01288E34
// -- named through rebuild/manifest/rtti-vtables.tsv) and returns `this`. One of 265
// bodies of this shape.

#define FABLE_RETAIL_CAISTATEGROUPBASE
#include "engine/CAIStateGroupBase.h"
class CThingAICreature; class CWorld;
struct CAIStateGroup_MinionGossip : CAIStateGroupBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
protected:
    virtual void InitStateGroup(const CWorld &, CThingAICreature &);
    virtual void Update();
    virtual bool IsRunnable();
    virtual void OnReplace();
    virtual bool IsStillValid() const;
    virtual long GetTimeToInitiate() const;
    virtual long GetTimeToRespond() const;
    virtual bool UseLineOfSight();
public:
    virtual bool IsTimingCritical() const;

    CAIStateGroup_MinionGossip();
};

CAIStateGroup_MinionGossip::CAIStateGroup_MinionGossip()
    : CAIStateGroupBase()
{
}