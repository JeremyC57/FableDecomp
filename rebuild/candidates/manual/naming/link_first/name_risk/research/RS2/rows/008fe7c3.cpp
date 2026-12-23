// CAIStateGroup_BanditPlayDice::CAIStateGroup_BanditPlayDice() -- base CAIStateGroupBase() then this class's vtable
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008FE7C3, oracle length 18 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; call CAIStateGroupBase::CAIStateGroupBase ; mov dword ptr [esi],offset CAIStateGroup_BanditPlayDice::`vftable' ; mov eax,esi ; pop esi ; ret
// Default constructor of a polymorphic class with no members of its own to initialise: the base
// constructor @ 0x008FD255 runs, then the compiler stores this class's vtable (0x0128AD54
// -- named through rebuild/manifest/rtti-vtables.tsv) and returns `this`. One of 265
// bodies of this shape.

#define FABLE_RETAIL_CAISTATEGROUPBASE
#include "engine/CAIStateGroupBase.h"
class CTCDiceGame; class CThingAICreature; class CWorld; enum EAIActionReturn;
struct CAIStateGroup_BanditPlayDice : CAIStateGroupBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
protected:
    virtual void InitStateGroup(const CWorld &, CThingAICreature &);
    virtual bool IsRunnable();
    virtual void Update();
    virtual void OnReplace();
    virtual CTCDiceGame *GetDiceGame();
    virtual long GetMarkerType();
    virtual bool PutWeaponAway();
    virtual EAIActionReturn Act();
public:
    CAIStateGroup_BanditPlayDice();
};

CAIStateGroup_BanditPlayDice::CAIStateGroup_BanditPlayDice()
    : CAIStateGroupBase()
{
}