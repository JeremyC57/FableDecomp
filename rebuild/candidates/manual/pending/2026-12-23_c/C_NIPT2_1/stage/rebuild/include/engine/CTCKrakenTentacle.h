#ifndef FABLE_ENGINE_CTCKRAKENTENTACLE_H
#define FABLE_ENGINE_CTCKRAKENTENTACLE_H
#ifdef FABLE_RETAIL_CTCKRAKENTENTACLE_TRACK_PASS26
#include "engine/CTCBase.h"
#include "engine/CKrakenTentacleDef.h"
#include "engine/CDefPointer.h"
#include "engine/CIntelligentPointer.h"
// Original layout from Ego_r, corroborated by native ReturnToDesiredPos and TrackTarget.
class CTCKrakenTentacle : public CTCBase {
#ifdef FABLE_RETAIL_KRAKEN_TENTACLE_CTOR_PASS33
public:
    CTCKrakenTentacle(CThing&);
    virtual void OnInitialActivate();
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    virtual void OnDie();
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
#endif
public:
    const CKrakenTentacleDef& GetTentacleDef() const { return *PTentacleDef; }
#ifdef FABLE_RETAIL_CTCKRAKENTENTACLE_ISREADYTORISE
    // Opt-in (row 0x00923CB0): FableWin.pdb ?IsReadyToRise@CTCKrakenTentacle@@QBE_NXZ. Declaration only, no layout change.
    bool IsReadyToRise() const;
#endif
#ifdef FABLE_RETAIL_CTCKRAKENTENTACLE_REMOVEOBSTRUCTION
    // Opt-in (row 0x007F0810): Ego_r.pdb and FableWin.pdb ?RemoveObstruction@CTCKrakenTentacle@@QAEXXZ. Declaration only, no layout change.
public:
    void RemoveObstruction();
#endif
private:
    void TrackTarget();
    CDefPointer<const CKrakenTentacleDef> PTentacleDef;
    CIntelligentPointer<CThing> PKraken, PObstruction, PRippleEffect;
    bool CanStrike, Tracking, IsStriking;
    long QueuedStrikeTick, LastStrikeTick, TickToRise;
    C3DVector DesiredPos;
    float FacingAngle;
    CCharString DummyName;
    bool DoneDeathStuff;
};
#endif
#endif
