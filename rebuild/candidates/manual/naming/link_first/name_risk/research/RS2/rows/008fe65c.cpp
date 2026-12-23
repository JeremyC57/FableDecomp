// CAIStateGroup_ServeFoodAtTavern::CAIStateGroup_ServeFoodAtTavern() -- base CAIStateGroupBase() then this class's vtable
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008FE65C, oracle length 18 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; call CAIStateGroupBase::CAIStateGroupBase ; mov dword ptr [esi],offset CAIStateGroup_ServeFoodAtTavern::`vftable' ; mov eax,esi ; pop esi ; ret
// Default constructor of a polymorphic class with no members of its own to initialise: the base
// constructor @ 0x008FD255 runs, then the compiler stores this class's vtable (0x0128AA7C
// -- named through rebuild/manifest/rtti-vtables.tsv) and returns `this`. One of 265
// bodies of this shape.

#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUP_SERVEFOOD_VIRTUAL_MODEL
#include "engine/CAIStateGroup_ServeFood.h"
class CThingBuilding;
struct CAIStateGroup_ServeFoodAtTavern : public CAIStateGroup_ServeFood {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
protected:
    virtual bool IsTime();
    virtual CThingBuilding *GetBuilding();
    virtual bool SetPlaceForSelf();
public:
    CAIStateGroup_ServeFoodAtTavern();
};

CAIStateGroup_ServeFoodAtTavern::CAIStateGroup_ServeFoodAtTavern()
    : CAIStateGroup_ServeFood()
{
}