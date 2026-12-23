// CAIStateGroup_JackOfBladesStage3::CAIStateGroup_JackOfBladesStage3() -- base CAIStateGroup_JackOfBladesBase() then this class's vtable
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009030B9, oracle length 18 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; call CAIStateGroup_JackOfBladesBase::CAIStateGroup_JackOfBladesBase ; mov dword ptr [esi],offset CAIStateGroup_JackOfBladesStage3::`vftable' ; mov eax,esi ; pop esi ; ret
// Default constructor of a polymorphic class with no members of its own to initialise: the base
// constructor @ 0x00902FE8 runs, then the compiler stores this class's vtable (0x0128D404
// -- named through rebuild/manifest/rtti-vtables.tsv) and returns `this`. One of 265
// bodies of this shape.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#include "engine/CAIStateGroupBase.h"
class CAIBrain; class CCharString; class CThingAICreature; enum EAIStateGroupType; enum EScriptAIPriority;
struct CAIStateGroup_JackOfBladesBase : public CAIStateGroupBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void Initialise(CAIBrain &, CThingAICreature &, long, EScriptAIPriority, const CCharString &);
    virtual EAIStateGroupType GetStateGroupType() const;
    virtual void Cleanup();
    virtual void OnReplace();
    virtual void OnActivate();
    virtual bool IsTimingCritical() const;
protected:
    virtual void SetupArena();
public:
    CAIStateGroup_JackOfBladesBase();                           // 0x00902FE8
};

struct CAIStateGroup_JackOfBladesStage3 : CAIStateGroup_JackOfBladesBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void Update();
    virtual void OnActivate();
protected:
    virtual bool IsRunnable();
public:
    CAIStateGroup_JackOfBladesStage3();
};

CAIStateGroup_JackOfBladesStage3::CAIStateGroup_JackOfBladesStage3()
    : CAIStateGroup_JackOfBladesBase()
{
}