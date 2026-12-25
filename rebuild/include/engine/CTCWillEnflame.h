#ifndef FABLE_ENGINE_CTCWILLENFLAME_H
#define FABLE_ENGINE_CTCWILLENFLAME_H
// CTCWillEnflame: base class and virtual functions of FableWin.pdb's class record, members of Ego_r.pdb. Includers define what engine/CTCBase.h needs first.
#include "engine/CTCBase.h"
#include "engine/CDefPointer.h"
#include "engine/CIntelligentPointer.h"
class CCharString; class CSpecialAbilitiesEnflameDef; class CThing; enum ETCInterfaceType;
class CTCWillEnflame : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCWillEnflame();   // 0x007A4310
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    virtual void OnKill();
    virtual void OnRemove();

public:
    CTCWillEnflame(CThing&);     // 0x007A43A0
private:
    bool                                           EnflameActionInitialised;   // +0x0c
    bool                                           Released;                   // +0x0d
    CDefPointer<const CSpecialAbilitiesEnflameDef> PDef;                       // +0x10
    long                                           SpellLevel;                 // +0x14
    CIntelligentPointer<CThing>                    PItemRemoved;               // +0x18
    bool                                           IsZTargetting;              // +0x20
    CIntelligentPointer<CThing>                    PTarget;                    // +0x21
};
#endif
