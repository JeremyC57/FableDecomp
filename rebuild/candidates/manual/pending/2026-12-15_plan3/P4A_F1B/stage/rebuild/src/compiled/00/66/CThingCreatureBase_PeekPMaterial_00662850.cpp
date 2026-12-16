// CThingCreatureBase::PeekPMaterial() const -- the base creature has no material: returns a null def pointer (built in the caller's
//   return slot)
// Leaf: ?PeekPMaterial@CThingCreatureBase@@UBE?AV?$CDefPointer@$$CBVCMaterialDef@@@@XZ
// Name: Ego_r + FableWin ?PeekPMaterial@CThingCreatureBase@@UBE?AV?$CDefPointer@$$CBVCMaterialDef@@@@XZ; RTTI vftable slot 58 of
//   CThingCreatureBase / CThingPlayerCreature (P4A_F1B; was the stand-in PeekPMaterial(long*)). The by-value class return travels as
//   the hidden pointer argument, hence `ret 4` and eax = that pointer.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00662850, oracle length 13 bytes.
// Grade: candidate -- generated for a repeated body shape and graded in the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); the batch README records the lane verdict.
//
// Retail bytes:  mov eax, dword ptr [esp + 4] ; mov dword ptr [eax], 0 ; ret 4
// Tiny-body shape `SetOut` synthesised from the instruction pattern (the class comes from the
// manifest label when it is a plain class name, else the method is landed under a descriptive
// placeholder); member names are descriptive. 
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefPointer.h"
class CMaterialDef;

class CThingCreatureBase { public:
    virtual CDefPointer<const CMaterialDef> PeekPMaterial() const;
};

CDefPointer<const CMaterialDef> CThingCreatureBase::PeekPMaterial() const
{
    return CDefPointer<const CMaterialDef>();
}