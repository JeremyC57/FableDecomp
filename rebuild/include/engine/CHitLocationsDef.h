#ifndef FABLE_ENGINE_CHITLOCATIONSDEF_H
#define FABLE_ENGINE_CHITLOCATIONSDEF_H
#include "engine/CSubDefClassBase.h"
#include "stlport/fable_containers.h"
// Retail RTTI 01232CB4 identifies CSubDefClassBase; original HitLocations vector at +40.
class CHitLocationsDef : public CSubDefClassBase {
public:
    static CCharString FABLE_FASTCALL StatGetTypeName();
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
    std::vector<long> HitLocations;
#ifdef FABLE_RETAIL_CHITLOCATIONSDEF_ALLOC
// Opt-in (agent DEF5, 2026-12-06, row 0x00453B92 CHitLocationsDef::Alloc): the static allocator ?Alloc@CHitLocationsDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb).
// Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
};
FABLE_STATIC_ASSERT_AT(14, sizeof(CHitLocationsDef)==52);
#endif
