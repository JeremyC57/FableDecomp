#ifndef FABLE_ENGINE_CTCSLEEP_H
#define FABLE_ENGINE_CTCSLEEP_H
#include "engine/CTCBase.h"
#include "engine/C3DVector.h"
#include "engine/ETCInterfaceType.h"
#include "fable_compiler.h"
// Retail opt-in (Codex pass 17): Ego_r complete 32-byte class and original
// public non-const getter. Native IsRunnable reads the stamp at +10h.
#ifdef FABLE_RETAIL_CTCSLEEP
class CTCSleep : public CTCBase {
public:
    static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType() { return TCI_SLEEP; }
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
#ifdef FABLE_RETAIL_CTCSLEEP_WAKE_PASS27
    void SetIsNotReadyToSleep() { IsReadyToSleep = false; }
    void SetLastFrameWokeUp(long frame) { LastFrameWokeUp = frame; }
    void SetFastTrack(bool fast) {
        FastTrack = fast;
        if (FastTrack) PosAtFastTrackSetting = GetParentThing().GetPos();
    }
#endif
    long GetLastFrameWokeUp() { return LastFrameWokeUp; }
#ifdef FABLE_RETAIL_CTCSLEEP_FASTTRACK
    // chunk Q15 (row 0x0092E130): Ego_r.pdb ?GetFastTrack@CTCSleep@@QAE_NXZ (out of line, 0x0092C3B0) and
    // ?GetIsReadyToSleep@CTCSleep@@QAE_NXZ (inline in retail: CAIStateGroup_MinionSleep::IsRunnable reads +0Ch).
    bool GetFastTrack();
    bool GetIsReadyToSleep() { return IsReadyToSleep; }
#endif
#ifdef FABLE_RETAIL_CTCSLEEP_READY
    // Opt-in (chunk 2026, row 0x0092DA20 CAIStateGroup_MinionSleep::Update): Ego_r.pdb / FableWin.pdb ?GetIsReadyToSleep@CTCSleep@@QAE_NXZ
    // (inline in retail: `mov al,[sleep+0Ch]`, 0x0092DEEE) and ?GetFastTrack@CTCSleep@@QAE_NXZ (out of line, landed 0x0092C3B0).
    bool GetIsReadyToSleep() { return IsReadyToSleep; }
    bool GetFastTrack();                                                 // 0x0092C3B0
#endif
#ifdef FABLE_RETAIL_CTCSLEEP_SETREADY
    // HP33 opt-in (2026-12-01, F561-1; NF561 overlay, row 0x0092D7C0 CAIStateGroup_GoToBed::Update): FableWin.pdb ?SetIsReadyToSleep@CTCSleep@@QAEXXZ, inline in retail
    // (`mov byte ptr [eax+0Ch],1`). Declaration with its body only: no layout change.
    void SetIsReadyToSleep() { IsReadyToSleep = true; }
#endif
protected:
    bool IsReadyToSleep;
    bool FastTrack;
    long LastFrameWokeUp;
    C3DVector PosAtFastTrackSetting;
};
FABLE_STATIC_ASSERT_AT(34, sizeof(CTCSleep)==32);
#endif
#endif
