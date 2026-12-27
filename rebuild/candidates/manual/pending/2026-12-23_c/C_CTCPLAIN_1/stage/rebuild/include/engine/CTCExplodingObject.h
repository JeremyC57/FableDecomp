#ifndef FABLE_ENGINE_CTCEXPLODINGOBJECT_H
#define FABLE_ENGINE_CTCEXPLODINGOBJECT_H
#ifdef FABLE_RETAIL_CTCEXPLODINGOBJECT_PASS22
// Original Ego_r layout48: CTCBase12, fields at0c..28; both PDBs name FrameUpdate/Explode.
#include "engine/CTCBase.h"
#include "engine/CDefPointer.h"
#include "engine/CIntelligentPointer.h"
class CExplodingObjectDef;
class CTCExplodingObject : public CTCBase {
public:
    virtual void FrameUpdate();                                          //  9 0x00750E30
#ifdef FABLE_RETAIL_VT_CTCEXPLODINGOBJECT
    // Opt-in (kit C_CTCPLAIN_1): the constructor and every virtual function of the class records of Ego_r.pdb and FableWin.pdb; class table 0x01269674. Declarations only.
    CTCExplodingObject(CThing&);                                         // 0x00750BE0
    virtual ~CTCExplodingObject();                                       //  0 0x007512A0; 0x00750CD0
    virtual void OnSerialise(CPersistContext&, bool);                    //  1 0x00750D30
    virtual void OnCreate();                                             //  4 0x00750B80
    virtual bool HasFrameUpdate() const;                                 //  8 0x00751290
    virtual void OnDie();                                                // 13 0x00750E20
    virtual ETCInterfaceType GetInterfaceType() const;                   // 21 0x00751250
    virtual CCharString GetClassTypeName() const;                        // 22 0x00751260
    virtual bool IsComponentSerialisable() const;                        // 23 0x00751280
    // The PDBs have three more, GetPropertiesStruct, SetFromPropertiesStruct and EditorDrawPreparePrimitivesForRendering: functions of the editor, not in Fable.exe's table.
#endif
#ifdef FABLE_RETAIL_EXPLOSION_HITS_PASS29
    static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType(){return TCI_EXPLODING_OBJECT;}
    void SetCountdownTimer(long);
#endif
private:
    void Explode();
    float MaxDamage;
    float Radius;
    long FireDamage;
    long CountdownTimer;
    bool TriggeredOnCreatureProximity;
    float TriggerRadius;
    CDefPointer<const CExplodingObjectDef> PDef;
    CIntelligentPointer<CThing> PProximityParticle;
};
FABLE_STATIC_ASSERT_AT(23, sizeof(CTCExplodingObject)==0x30);
#endif
#endif
