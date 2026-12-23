// CAIStateGroup_ThrowLogsOnFire::CAIStateGroup_ThrowLogsOnFire() -- base CAIStateGroup_MoveGoodsBase() then this class's vtable
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008FDAED, oracle length 18 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; call CAIStateGroup_MoveGoodsBase::CAIStateGroup_MoveGoodsBase ; mov dword ptr [esi],offset CAIStateGroup_ThrowLogsOnFire::`vftable' ; mov eax,esi ; pop esi ; ret
// Default constructor of a polymorphic class with no members of its own to initialise: the base
// constructor @ 0x008FDA5D runs, then the compiler stores this class's vtable (0x012899C4
// -- named through rebuild/manifest/rtti-vtables.tsv) and returns `this`. One of 265
// bodies of this shape.

#define FABLE_RETAIL_CAISTATEGROUP_MOVEGOODSBASE_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_FILTER
#define FABLE_RETAIL_CAISTATEGROUP_MOVEGOODSBASE
#include "engine/C3DVector.h"
#include "engine/CAIStateGroup_MoveGoodsBase.h"
struct CAIStateGroup_ThrowLogsOnFire : CAIStateGroup_MoveGoodsBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void Update();
    virtual bool IsRunnable();

    CAIStateGroup_ThrowLogsOnFire();
};

CAIStateGroup_ThrowLogsOnFire::CAIStateGroup_ThrowLogsOnFire()
    : CAIStateGroup_MoveGoodsBase()
{
}