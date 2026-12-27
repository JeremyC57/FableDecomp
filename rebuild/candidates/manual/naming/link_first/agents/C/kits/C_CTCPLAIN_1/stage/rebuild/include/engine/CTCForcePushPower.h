#ifndef FABLE_ENGINE_CTCFORCEPUSHPOWER_H
#define FABLE_ENGINE_CTCFORCEPUSHPOWER_H
// CTCForcePushPower : CTCBase, 0x28 bytes, class table 0x0126C9BC of 28 slots (RTTI .?AVCTCForcePushPower@@).
// Members: Ego_r.pdb, 40 bytes; Fable.exe has the same offsets (constructor 0x007A54A0), and 0x004D4D1C allocates 0x28 bytes for it. Functions and access: the class records of Ego_r.pdb and FableWin.pdb, in their order,
// without the static Alloc, StatGetInterfaceType and StatGetClassTypeName. No other difference between the PDBs and Fable.exe.
#include "engine/CTCBase.h"
#include "engine/CDefPointer.h"
#include "engine/CIntelligentPointer.h"
#include "engine/ETCInterfaceType.h"
#include "fable_string.h"
class CThing;
class CSpecialAbilitiesForcePushDef;
class CTCForcePushPower : public CTCBase {
public:
    virtual ETCInterfaceType GetInterfaceType() const;                   // 21 0x007A6130
    virtual CCharString GetClassTypeName() const;                        // 22 0x007A6140
    CTCForcePushPower(CThing&);                                          // 0x007A54A0
    virtual ~CTCForcePushPower();                                        //  0 0x007A62D0; 0x007A5460
    virtual bool HasFrameUpdate() const;                                 //  8 0x007A6160
    virtual void FrameUpdate();                                          //  9 0x007A56B0
    virtual void OnKill();                                               // 14 0x007A5440
    virtual void OnRemove();                                             //  2 0x007A5450
    void SetAICasting(long);
    void CancelMove();
    void SetPItemRemoved(CIntelligentPointer<CThing>);
    void SetIgnoreFrienedlies(bool);                                     // spelt so in both PDBs
private:
    void PlayCastSound();
    void FinalCleanup();
    CDefPointer<const CSpecialAbilitiesForcePushDef> PDef;               // +0x0c
    long                                             SpellLevel;         // +0x10
    CIntelligentPointer<CThing>                      PItemRemoved;       // +0x14
    bool                                             Casted;             // +0x1c
    long                                             CurTimeDelayBetweenCastsFrames;   // +0x20
    bool                                             IgnoreFriendlies;   // +0x24
};
FABLE_STATIC_ASSERT(sizeof(CTCForcePushPower) == 0x28);
#endif
