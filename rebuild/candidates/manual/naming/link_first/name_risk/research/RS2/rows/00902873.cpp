// CAIStateGroup_MinionBehaviourPodiumEmoteNeutral::CAIStateGroup_MinionBehaviourPodiumEmoteNeutral() -- base CAIStateGroup_MinionBehaviourCrowdBase() then this class's vtable
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00902873, oracle length 18 bytes.
// Name fix (NF380): the base at 0x009009EA is CAIStateGroup_MinionBehaviourCrowdBase (retail RTTI base list (ghidra_out/rtti_bases.tsv) and the FableWin (debug) caller agree; was CAIStateGroup_CarryCrateAndFollow).
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; call CAIStateGroup_MinionBehaviourCrowdBase::CAIStateGroup_MinionBehaviourCrowdBase ; mov dword ptr [esi],offset CAIStateGroup_MinionBehaviourPodiumEmoteNeutral::`vftable' ; mov eax,esi ; pop esi ; ret
// Default constructor of a polymorphic class with no members of its own to initialise: the base
// constructor @ 0x009009EA runs, then the compiler stores this class's vtable (0x0128D16C
// -- named through rebuild/manifest/rtti-vtables.tsv) and returns `this`. One of 265
// bodies of this shape.

#define FABLE_RETAIL_CAISTATEGROUPBASE
#include "engine/CAIStateGroup_MinionBehaviourCrowdBase.h"
struct CAIStateGroup_MinionBehaviourPodiumEmoteNeutral : CAIStateGroup_MinionBehaviourCrowdBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual bool IsRunnableLeaf();
    virtual void UpdateLeaf();
    virtual void CleanupLeaf();
    virtual void InitLeaf();
    virtual void OnActivate();

    CAIStateGroup_MinionBehaviourPodiumEmoteNeutral();
};

CAIStateGroup_MinionBehaviourPodiumEmoteNeutral::CAIStateGroup_MinionBehaviourPodiumEmoteNeutral()
    : CAIStateGroup_MinionBehaviourCrowdBase()
{
}