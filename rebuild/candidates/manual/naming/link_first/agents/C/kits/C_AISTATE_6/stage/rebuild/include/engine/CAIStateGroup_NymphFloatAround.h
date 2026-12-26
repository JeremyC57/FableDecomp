#ifndef FABLE_ENGINE_CAISTATEGROUP_NYMPHFLOATAROUND_H
#define FABLE_ENGINE_CAISTATEGROUP_NYMPHFLOATAROUND_H
// CAIStateGroup_NymphFloatAround : CAIStateGroupBase. Class table 0x0128C134 (Fable.exe). Base, names, access and members: Ego_r.pdb and FableWin.pdb.
// Offsets: those of Fable.exe, which are Ego_r.pdb's; FableWin.pdb has every member 4 bytes later.
// Both PDBs mark the default constructor and the destructor as compiler-generated, so the class declares neither.
// Needs FABLE_RETAIL_CAISTATEGROUPBASE and FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS; FABLE_RETAIL_CINTELLIGENTPOINTER for the pointer member.
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CAIStateGroupBase.h"
class CThing;
class CThingCreatureBase;
class CCharString;
class CAIStateGroup_NymphFloatAround : public CAIStateGroupBase {
public:
    static CAIStateGroupBase* FABLE_FASTCALL Alloc();                    // 0x00902686
    static CCharString FABLE_FASTCALL GetName();                         // 0x008FDE78
    virtual void OnReplace();                                            // slot 10 0x0091C130
    virtual bool IsRunnable();                                           // slot 11 0x0091C0D0
    virtual void Update();                                               // slot 12 0x0091C3D0
private:
    CIntelligentPointer<CThingCreatureBase> PEnemy;                      // +0x14
    CIntelligentPointer<CThing> LimboEffect;                             // +0x1c
};
FABLE_STATIC_ASSERT(sizeof(CAIStateGroup_NymphFloatAround) == 0x24);
#endif // FABLE_ENGINE_CAISTATEGROUP_NYMPHFLOATAROUND_H
