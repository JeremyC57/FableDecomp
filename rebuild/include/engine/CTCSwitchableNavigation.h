#ifndef FABLE_ENGINE_CTCSWITCHABLENAVIGATION_H
#define FABLE_ENGINE_CTCSWITCHABLENAVIGATION_H
// Original types: Ego_r and FableWin TPI; named donor calls and native field accesses.
#include "engine/CTCBase.h"
class CTCSwitchableNavigation:public CTCBase {
public:
 static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType(){return (ETCInterfaceType)121;}
#ifdef FABLE_RETAIL_VT_CTCSWITCHABLENAVIGATION
 // Opt-in (rows 0x004D483F, 0x004D486F, 0x007876D0): what the class table 0x0123C02C holds of this class, with the constructor. Names, access and
 // signatures: Ego_r.pdb and FableWin.pdb; the constructor and the virtual destructor: FableWin.pdb. No layout change.
 CTCSwitchableNavigation(CThing& thing):CTCBase(thing),MapIndex(0){}  // 0x004D483F
 virtual ~CTCSwitchableNavigation();                                 // slot 0  0x004D486F (scalar deleting); 0x007876D0
 virtual void OnCreate();                                            // slot 4  0x00787550
 virtual void InitialActivate();                                     // slot 5  0x00787690
 virtual void OnSetInLimbo(bool);                                    // slot 16 0x007875D0
 virtual ETCInterfaceType GetInterfaceType()const;                   // slot 21 0x004D485B
 virtual CCharString GetClassTypeName()const;                        // slot 22 0x004D485F
#endif
 void SetAsBlockingNavigation(bool);
#ifdef FABLE_RETAIL_CTCSWITCHABLENAVIGATION_WOULDBLOCKPOS
 // Opt-in (row 0x0082DB00), off by default: Ego_r.pdb ?WouldBlockPos@CTCSwitchableNavigation@@QAE_NABVC3DVector@@@Z. Declaration only.
 bool WouldBlockPos(const class C3DVector& pos);                      // 0x00787620
#endif
private:long MapIndex;
};
FABLE_STATIC_ASSERT_AT(11, sizeof(CTCSwitchableNavigation)==16);
#endif
