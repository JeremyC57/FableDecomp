// CAIStateGroup_GameMaster::CAIStateGroup_GameMaster() -- base CAIStateGroup_GoToPub() then this class's vtable
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0090032F, oracle length 18 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; call CAIStateGroup_GoToPub::CAIStateGroup_GoToPub ; mov dword ptr [esi],offset CAIStateGroup_GameMaster::`vftable' ; mov eax,esi ; pop esi ; ret
// Default constructor of a polymorphic class with no members of its own to initialise: the base
// constructor @ 0x00900173 runs, then the compiler stores this class's vtable (0x0128BFC4
// -- named through rebuild/manifest/rtti-vtables.tsv) and returns `this`. One of 265
// bodies of this shape.

#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUP_GOTOPUB
#include "engine/CAIStateGroup_GoToPub.h"
class CThingAICreature; class CWorld;
struct CAIStateGroup_GameMaster : CAIStateGroup_GoToPub {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
protected:
    virtual void InitStateGroup(const CWorld &, CThingAICreature &);
    virtual void OnActivate();
    virtual bool IsRunnable();
    virtual void Update();
    virtual void OnReplace();
    virtual bool GetSeat();
    virtual bool ChooseAction();
    virtual bool InitCreaturePosition();
public:
    CAIStateGroup_GameMaster();
};

CAIStateGroup_GameMaster::CAIStateGroup_GameMaster()
    : CAIStateGroup_GoToPub()
{
}