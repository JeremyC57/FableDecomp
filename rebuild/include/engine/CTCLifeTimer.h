#ifndef FABLE_ENGINE_CTCLIFETIMER_H
#define FABLE_ENGINE_CTCLIFETIMER_H
// CTCLifeTimer : CTCBase, 0x14 bytes, class table 0x012706A4 of 28 slots (RTTI .?AVCTCLifeTimer@@).
// Members: Ego_r.pdb, 20 bytes; Fable.exe has the same offsets (constructor 0x007E5970), and 0x004D652D allocates 0x14 bytes for it. Functions and access: the class records of Ego_r.pdb and FableWin.pdb, in their order,
// without the static Alloc, StatGetInterfaceType and StatGetClassTypeName. No other difference between the PDBs and Fable.exe.
// Both PDBs mark the destructor as the compiler's.
#include "engine/CTCBase.h"
#include "engine/ETCInterfaceType.h"
#include "fable_string.h"
class CThing;
class CTCLifeTimer : public CTCBase {
public:
    virtual ETCInterfaceType GetInterfaceType() const;                   // 21 0x007E5AD0
    virtual CCharString GetClassTypeName() const;                        // 22 0x007E5AE0
    CTCLifeTimer(CThing&);                                               // 0x007E5970
    virtual bool HasFrameUpdate() const;                                 //  8 0x007E5B00
    virtual void FrameUpdate();                                          //  9 0x007E59B0
    void SetLifeTimeInSeconds(float);
    void SetToFadeOutBeforeKill(bool);
    void SetToPerformOnDie(bool);
private:
    long FramesLeft;                                                     // +0x0c
    bool FadeOutBeforeKill;                                              // +0x10
    bool PerformOnDie;                                                   // +0x11
};
FABLE_STATIC_ASSERT(sizeof(CTCLifeTimer) == 0x14);
#endif
