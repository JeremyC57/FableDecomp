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
#ifdef FABLE_RETAIL_CTCWILLENFLAME_SETPTARGET
    // Opt-in (row 0x007A4350): Ego_r.pdb and FableWin.pdb ?SetPTarget@CTCWillEnflame@@QAEXPAVCThing@@_N@Z. Declaration only, no layout change.
public:
    void SetPTarget(CThing* target, bool isZTargetting);
#endif
#ifdef FABLE_RETAIL_CTCWILLENFLAME_CAST_SETTERS
    // Opt-in (row 0x008BA220): members of FableWin.pdb that retail expands there. Needs FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN and _COPY. No layout change.
public:
    static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType() { return TCI_WILL_ENFLAME; }
    void SetEnflameActionInitialised(bool initialised) { EnflameActionInitialised = initialised; }
    void SetAICasting(long level) { SpellLevel = level; }
    void SetPItemRemoved(CIntelligentPointer<CThing> item) { PItemRemoved = item; }
#endif
#ifdef FABLE_RETAIL_CTCWILLENFLAME_CANCELMOVE
    // Opt-in (row 0x008BA3C0): Ego_r.pdb and FableWin.pdb ?CancelMove@CTCWillEnflame@@QAEXXZ (0x007A44C0) and FableWin.pdb
    // ?HasSpellBeenReleased@CTCWillEnflame@@QBE_NXZ, which retail expands there. No layout change.
public:
    void CancelMove();           // 0x007A44C0
    bool HasSpellBeenReleased() const { return Released; }
#endif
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
