#ifndef FABLE_ENGINE_CTCJACKSHIELD_H
#define FABLE_ENGINE_CTCJACKSHIELD_H
// Original types: Ego_r and FableWin TPI; named donor calls and native field accesses.
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
class CTCJackShield:public CTCBase {
public:
 static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType(){return (ETCInterfaceType)36;}
 void EnableShield(bool);
 CIntelligentPointer<CThing> PEmitter;
#ifdef FABLE_RETAIL_VT_CTCJACKSHIELD
// Off by default. Constructor and virtual functions as in Ego_r.pdb and FableWin.pdb; class table 0x01266EFC, slot beside each. Declarations only.
public:
    CTCJackShield(CThing& thing);
    virtual ETCInterfaceType GetInterfaceType() const;                                              // slot 21
    virtual CCharString GetClassTypeName() const;                                                   // slot 22
    virtual void OnInitialActivate();                                                               // slot 6
#endif // FABLE_RETAIL_VT_CTCJACKSHIELD
};
FABLE_STATIC_ASSERT_AT(12, sizeof(CTCJackShield)==20);
#endif
