#ifndef FABLE_ENGINE_CSOUNDRECEIVERLH_H
#define FABLE_ENGINE_CSOUNDRECEIVERLH_H
// CASoundReceiver and CSoundReceiverLH, the listener of the sound module. RTTI .?AVCSoundReceiverLH@@ : CASoundReceiver : CBaseClass; class
// tables 0x0129E754 (CASoundReceiver, slots 1 to 4 pure) and 0x0129E76C (CSoundReceiverLH), five slots each. No PDB of the game lists either class.
// Slot 2 MovePos is a public symbol of the Anniversary PDB (CSoundReceiverUN). Slots 1 and 4 set and return the position: SetPos and GetPos as in the
// neighbour CASoundEmitter; slot 3 takes the forward and the up vector (CWorld::RenderUpdate 0x0049E080). Best evidence, descriptive_names.tsv.
#include "engine/CBaseClass.h"
#include "engine/C3DVector.h"
class CSoundManagerLH;
class CASoundReceiver : public CBaseClass {
public:
#ifdef FABLE_RETAIL_CASOUNDRECEIVER_CTOR_DECL                                                // opt-in (row 0x00AACF40): the constructor, out of line in Fable.exe
    CASoundReceiver();
#endif
    virtual void SetPos(const C3DVector& position) = 0;                                 // slot 1
    virtual void MovePos(const C3DVector& position) = 0;                                // slot 2
    virtual void SetOrientation(const C3DVector& forward, const C3DVector& up) = 0;          // slot 3
    virtual const C3DVector& GetPos() = 0;                                              // slot 4
};
class CSoundReceiverLH : public CASoundReceiver {
public:
    CSoundReceiverLH(CSoundManagerLH* manager);                                              // 0x00AAD020
    virtual void SetPos(const C3DVector& position);                                     // slot 1 0x00AAD060
    virtual void MovePos(const C3DVector& position);                                    // slot 2 0x00AACF90
    virtual void SetOrientation(const C3DVector& forward, const C3DVector& up);              // slot 3 0x00AAD090
    virtual const C3DVector& GetPos();                                                  // slot 4 0x00AACFA0
    void Commit();                                                                           // 0x00AACFB0
private:
    C3DVector Position;                                                                      // +0x04
    C3DVector Up;                                                                            // +0x10
    C3DVector Forward;                                                                       // +0x1C
    CSoundManagerLH* Manager;                                                                // +0x28
};
#endif
