#ifndef FABLE_ENGINE_CAISTATEGROUP_BIRDFLYTOFOOD_H
#define FABLE_ENGINE_CAISTATEGROUP_BIRDFLYTOFOOD_H
// CAIStateGroup_BirdFlyToFood : CAIStateGroup_FlyingThingBase. Class table 0x0128961C (Fable.exe). Base, names, access and members: Ego_r.pdb and FableWin.pdb.
// Offsets: those of Fable.exe, which are Ego_r.pdb's; FableWin.pdb has every member 4 bytes later.
// Both PDBs mark the default constructor and the destructor as compiler-generated, so the class declares neither.
// Needs FABLE_RETAIL_CAISTATEGROUPBASE and FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS; a file that creates one, FABLE_RETAIL_CAISTATEGROUP_FLYINGTHINGBASE_CTOR.
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "engine/C3DVector.h"
#include "engine/CAIStateGroup_FlyingThingBase.h"
class CCharString;
class CAIBrain; class CThingAICreature;
class CAIStateGroup_BirdFlyToFood : public CAIStateGroup_FlyingThingBase {
public:
    static CAIStateGroupBase* FABLE_FASTCALL Alloc();                    // 0x008FF88E
    static CCharString FABLE_FASTCALL GetName();                         // 0x008FD83B
    virtual void Initialise(CAIBrain& brain, CThingAICreature& creature, long priority, EScriptAIPriority script_priority, const CCharString& name); // slot 1 0x008FD860
    virtual bool IsRunnable();                                           // slot 11 0x00913F30
    virtual void Update();                                               // slot 12 0x00913F00
private:
    C3DVector FoodPos;                                                   // +0x24
    unsigned long FrameLastFoundFood;                                    // +0x30
};
FABLE_STATIC_ASSERT(sizeof(CAIStateGroup_BirdFlyToFood) == 0x34);
#endif // FABLE_ENGINE_CAISTATEGROUP_BIRDFLYTOFOOD_H
