#ifndef FABLE_ENGINE_CTCTAVERNBAR_H
#define FABLE_ENGINE_CTCTAVERNBAR_H
#include "engine/ETCInterfaceType.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
class CThingObject;
class CThingAICreature;
// Ego_r's 36-byte donor has a 16-byte vector. Retail's 12-byte STLport
// vector puts Barman at +0x18, confirmed by the constructor at 007B9FC0.
class CTCTavernBar : public CTCBase {
public:
    CTCTavernBar(CThing& parent);
    static CTCBase* FABLE_FASTCALL Alloc(CThing& parent);
#ifdef FABLE_RETAIL_CTCTAVERNBAR_INLINE_CLASS_NAME
    static CCharString FABLE_FASTCALL StatGetClassTypeName() { return CCharString("CTCTavernBar", -1); }
#else
    static CCharString FABLE_FASTCALL StatGetClassTypeName();
#endif
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void OnInitialActivate();
#ifdef FABLE_RETAIL_CTCTAVERNBAR_FREESLOT_DECL
    // Ego_r.pdb / FableWin.pdb ?FreeSlot@CTCTavernBar@@QAEXJ@Z (public). Declaration only.
    void FreeSlot(long index);                                              // 0x007BA4F0
#endif
#ifdef FABLE_RETAIL_CTCTAVERNBAR_JUGS
    // Opt-in (rows 0x007B9F60 0x00969470): both public in Ego_r.pdb, FableWin.pdb and Ego_d.pdb. Declarations only.
    CIntelligentPointer<CThingObject> GetJug(long slot);                 // 0x007B9F60
    bool GetEmptyJugSlot(CThing& creature, class C3DVector& pos, class CRightHandedSet& rh_set, long& action_point, long& slot);   // 0x007BA1D0
#endif
private:
    std::vector<CIntelligentPointer<CThingObject> > Jugs;
    CIntelligentPointer<CThingAICreature> Barman;
};
FABLE_STATIC_ASSERT_AT(27, sizeof(CTCTavernBar)==0x20);
#endif
