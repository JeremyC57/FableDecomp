#ifndef FABLE_ENGINE_CTCHEROCENTREDOORMARKER_H
#define FABLE_ENGINE_CTCHEROCENTREDOORMARKER_H
// CTCHeroCentreDoorMarker: base class and virtual functions of FableWin.pdb's class record, members of Ego_r.pdb.
#ifndef FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE
#endif
#ifndef FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#endif
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
class CCharString; class CPersistContext; class CThing; enum EHeroCentreDoorType; enum ETCInterfaceType;
#pragma pack(push, 1)
class CTCHeroCentreDoorMarker : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCHeroCentreDoorMarker();
    virtual void OnInitialActivate();
    virtual bool IsComponentSerialisable() const;
    virtual void OnSerialise(CPersistContext &, bool);
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();

public:
    CTCHeroCentreDoorMarker(CThing &);
private:
    float                       Radius;                      // +0x0c
    EHeroCentreDoorType         DoorType;                    // +0x10
    bool                        HeroInsideRadius;            // +0x14
    CIntelligentPointer<CThing> PParticle;                   // +0x15
    CIntelligentPointer<CThing> PHeroCentre;                 // +0x1d
};
#pragma pack(pop)
#endif
