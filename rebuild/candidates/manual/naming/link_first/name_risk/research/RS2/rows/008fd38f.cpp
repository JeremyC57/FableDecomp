// CAIStateGroup_MinionGuardFollowPlayer::CAIStateGroup_MinionGuardFollowPlayer() -- base CAIStateGroupBase() then this class's vtable
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008FD38F, oracle length 18 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; call CAIStateGroupBase::CAIStateGroupBase ; mov dword ptr [esi],offset CAIStateGroup_MinionGuardFollowPlayer::`vftable' ; mov eax,esi ; pop esi ; ret
// Default constructor of a polymorphic class with no members of its own to initialise: the base
// constructor @ 0x008FD255 runs, then the compiler stores this class's vtable (0x01288DCC
// -- named through rebuild/manifest/rtti-vtables.tsv) and returns `this`. One of 265
// bodies of this shape.

#define FABLE_RETAIL_CAISTATEGROUPBASE
#include "engine/CAIStateGroupBase.h"
class CAIBrain; class CCharString; class CThingAICreature; enum EScriptAIPriority;
struct CAIStateGroup_MinionGuardFollowPlayer : CAIStateGroupBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void Initialise(CAIBrain &, CThingAICreature &, long, EScriptAIPriority, const CCharString &);
    virtual bool IsRunnable();
    virtual void Update();
    virtual bool IsStillValid() const;
    virtual void OnReplace();
protected:
    virtual bool IsStillValidInternal(bool) const;
public:
    CAIStateGroup_MinionGuardFollowPlayer();
};

CAIStateGroup_MinionGuardFollowPlayer::CAIStateGroup_MinionGuardFollowPlayer()
    : CAIStateGroupBase()
{
}