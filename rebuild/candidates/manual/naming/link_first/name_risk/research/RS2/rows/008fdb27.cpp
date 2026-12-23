// CAIStateGroup_Clean::CAIStateGroup_Clean() -- the CAIStateGroupBase constructor (0x008FD255), the word at +0x18 cleared (before the vtable store in this size-optimised module), this class's vtable (0x01289A4C)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008FDB27, length 22 bytes.
// The chunk label "CInterestingToVillagersDef::CInterestingToVillagersDef" is propagated; the vtable names the class. Shape: `and dword ptr [esi+18h],0`, `mov eax,esi`.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#include "engine/CAIStateGroupBase.h"
class CThingAICreature; class CThingBuilding; class CWorld;
#pragma optimize("s", on)
struct CAIStateGroup_Clean : CAIStateGroupBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
protected:
    virtual void OnActivate();
    virtual void InitStateGroup(const CWorld &, CThingAICreature &);
    virtual void Update();
    virtual bool IsRunnable();
    virtual CThingBuilding *GetBuilding() = 0;
public:
    virtual void OnReplace();
                    // vtable 0x01289A4C
    unsigned char _tail_of_base[4];                      // the shared base class is 4 bytes shorter than retail's
    long FrameToClean;                                     // +0x18
    CAIStateGroup_Clean();
};

CAIStateGroup_Clean::CAIStateGroup_Clean()
    : CAIStateGroupBase(), FrameToClean(0)
{
}