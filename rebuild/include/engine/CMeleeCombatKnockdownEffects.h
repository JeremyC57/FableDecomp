#ifndef FABLE_ENGINE_CMELEECOMBATKNOCKDOWNEFFECTS_H
#define FABLE_ENGINE_CMELEECOMBATKNOCKDOWNEFFECTS_H
// CMeleeCombatKnockdownEffects (new shared header, kit C_HEROCOMBAT_1): what happens to camera, light and speed when a melee blow knocks a thing down. Order, access and
// signatures: the class records of Ego_r.pdb and FableWin.pdb. RTTI .?AVCMeleeCombatKnockdownEffects@@ : CParentDefClassBase; vtable 0x01234DC4, 25 slots, of which this
// class overrides 0 (deleting destructor 0x00458D23), 18, 19 and 20. Default constructor (0x00458C87), copy constructor, destructor and assignment (0x004625FD) are the
// compiler's in both PDBs, so none is declared. Members: Ego_r.pdb names; retail offsets are 4 below Ego_r.pdb (the base has 0x39 bytes in retail).
#ifndef FABLE_RETAIL_DEF_CLASS_BASE
#error engine/CMeleeCombatKnockdownEffects.h is the retail def model: define FABLE_RETAIL_DEF_CLASS_BASE before including it
#else
#include "fable_compiler.h"
#include "engine/CParentDefClassBase.h"
class CMeleeCombatKnockdownEffects : public CParentDefClassBase {
public:
    virtual void Copy(const CDefClassBase* other);                       // slot 19 0x004625F8
    virtual unsigned long GetSizeofClass();                              // slot 20 0x00458C99
    static CDefClassBase* FABLE_FASTCALL Alloc();                        // 0x00462654
    long  BlendInFrames;                                                 // +0x3C
    long  BlendOutFrames;                                                // +0x40
    long  AttackerLightingChannel;                                       // +0x44
    long  TargetLightingChannel;                                         // +0x48
    long  EnvironmentTheme;                                              // +0x4C
    bool  CameraFOVChange;                                               // +0x50
    bool  CameraPan;                                                     // +0x51
    float AttackerAndTargetSpeedMultiplier;                              // +0x54
    bool  PauseEntities;                                                 // +0x58
    bool  NonAttackingEntities;                                          // +0x59
    bool  AttackerInvulnerable;                                          // +0x5A
    virtual void Transfer(CPersistContext& context);                     // slot 18 0x00458C9D
};
FABLE_STATIC_ASSERT(sizeof(CMeleeCombatKnockdownEffects) == 0x5C);
#endif // FABLE_RETAIL_DEF_CLASS_BASE
#endif // FABLE_ENGINE_CMELEECOMBATKNOCKDOWNEFFECTS_H
