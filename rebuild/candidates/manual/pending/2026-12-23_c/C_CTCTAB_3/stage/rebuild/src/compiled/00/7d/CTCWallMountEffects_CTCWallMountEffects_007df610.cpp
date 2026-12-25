// CTCWallMountEffects::CTCWallMountEffects(CThing&) -- CTCBase(thing), own vtable, null def / creature pointers, effect never used, then resolve the owner def's wall-mount sub-def
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Leaf: ??0CTCWallMountEffects@@QAE@AAVCThing@@@Z
// Ported 2026-11-16 onto the shared engine/CTCBase.h: the local base model CTCBase_Calls (which bound ??0CTCBase_Calls@@QAE@PAVCThing@@@Z to 0x00686800) is gone;
//   the base call is ??0CTCBase@@QAE@AAVCThing@@@Z and this constructor takes CThing& as Ego_r.pdb and FableWin.pdb spell it (??0CTCWallMountEffects@@QAE@AAVCThing@@@Z).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007DF610, length 85 bytes (+ int3 padding).
// Callees: CTCBase::CTCBase(CThing&) @ 0x00686800 (manifest "CEngineSubPrimitive2DClockSprite" is propagated),
// CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10, CDefClassBase::GetSubDef<CWallMountEffectsDef>
// @ 0x007DF9E0 (manifest "GetSubDef<CAICreatureWillPowerIndicatorDef>" is the propagated template name).
// Vtables: CTCWallMountEffects 0x0126FC84, CIntelligentPointer<CThingCreatureBase> 0x0123E7D8.
// Layout (Ego_r.pdb CTCWallMountEffects, 36 bytes): CTCBase 0xc, PDef +0x0c (CDefPointer), WaitingForConfirmation
// +0x10, CreaturePerformingAction +0x14 (CIntelligentPointer, 8 bytes), FrameEffectLastUsed +0x1c, ObjectWasGamePersistant
// +0x20.
// Shape: the derived vtable is stored first, the null def pointer (inline constructor) and the confirmation
// enum are cleared around the creature pointer's base call, its vtable follows; FrameEffectLastUsed starts at
// 0xC0000000 (a "long ago" frame); the body then asks the owner's def (CThing +0x70) for the sub-def into PDef.
// Naming (wfr3 C26): the sub-def call is the member template declared in engine/CDefClassBase.h (declaration only;
//   CDefClassBase_GetSubDef.h is not included, so the call stays out of line) on the shared engine/CDefPointer.h handle:
//   ??$GetSubDef@VCWallMountEffectsDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCWallMountEffectsDef@@@@@Z, the target's own self
//   (was the stand-in ?GetSubDef@CDefClassBase@@QAE_NPAUCDefPointer_CWallMountEffectsDef@@@Z over row-local CDefClassBase / CDefPointer_CWallMountEffectsDef / CDefPointer_CThingDef / CThing models). The parent thing is the engine/CThing.h
//   thing (no row-local CThing view): its def is read in place through PeekBaseDef() (+0x70, inline: `return *PBaseDef;`).
//   CWallMountEffectsDef is only named here (forward declaration).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"                     // CTCBase(CThing&) 0x00686800 ??0CTCBase@@QAE@AAVCThing@@@Z
class CThing;
class CWallMountEffectsDef;

class CBaseObject;
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
class CCharString; class CPersistContext; enum ETCInterfaceType;

// Scaffolding, not retail: the two functions of engine/CDefPointer.h once more, with the same bodies. They stand here so that the pragma at the end of the file does not reach them (homes 0x007DF950 and 0x007DF980, compiled for speed).
template<> inline void CDefPointer<const CWallMountEffectsDef>::Release()
{
    if (Object) {
        CDefPointeeBase* object = Object;
        if (--object->IVRefCount == 0)
            object->Delete();
        Object = 0;
    }
}
template<> inline CDefPointer<const CWallMountEffectsDef>::~CDefPointer() { Release(); }
class CThingCreatureBase;

enum EWallMountEffectsConfirmationType { WALL_MOUNT_CONFIRMATION_NONE = 0 };

class CTCWallMountEffects : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void FrameUpdate();
    virtual bool HasFrameUpdate() const;
    virtual void OnInitialActivate();
    virtual void OnSerialise(CPersistContext &, bool);
    virtual bool IsComponentSerialisable() const;
 public:                // vtable 0x0126FC84
    CDefPointer<const CWallMountEffectsDef> PDef;                       // +0x0c
    EWallMountEffectsConfirmationType       WaitingForConfirmation;     // +0x10
    CIntelligentPointer<CThingCreatureBase>  CreaturePerformingAction;   // +0x14
    long                                    FrameEffectLastUsed;        // +0x1c
    bool                                    ObjectWasGamePersistant;    // +0x20
    CTCWallMountEffects(CThing& thing);
};

CTCWallMountEffects::CTCWallMountEffects(CThing& thing)
    : CTCBase(thing)
    , WaitingForConfirmation(WALL_MOUNT_CONFIRMATION_NONE)
    , FrameEffectLastUsed((long)0xC0000000)
    , ObjectWasGamePersistant(false)
{
    ParentThing->PeekBaseDef().GetSubDef(&PDef);
}

#pragma optimize("s", on)   // the copies of CIntelligentPointer<T>'s deleting destructor are compiled for size, as Fable.exe has them (0x004D6915); the function above is not affected
