#ifndef FABLE_ENGINE_CCREATUREGENERATORDEF_H
#define FABLE_ENGINE_CCREATUREGENERATORDEF_H
#include "engine/CSubDefClassBase.h"
#include "engine/CDefString.h"
#include "stlport/fable_containers.h"
class CCreatureGeneratorDef : public CSubDefClassBase {
public:
    std::vector<long> RandomEffects;
    CDefString RandomSoundCriteria;
    long SecondsBetweenEffects;
    long SecondsBetweenSoundEffects;
#ifdef FABLE_RETAIL_CCREATUREGENERATORDEF_VIRTUAL_DECLS
    // Opt-in (wfh5 F-WN3A-1; unit 0x004DE1DF the implicit constructor + 0x004E0529 the scalar deleting destructor): declarations only, no
    // layout change. The overrides retail's vftable 0x01241384 holds in slots 18 / 19 / 20 (rebuild/manifest/rtti-vtables-full.tsv:
    // Transfer 0x0074C5F0, Copy 0x004E2442, GetSizeofClass 0x004DE200), in the
    // spellings of the pure virtuals of engine/CDefClassBase.h: each overrides a base virtual, no new slot. Without them the class is
    // abstract and VC7.1 cannot emit its vftable or its deleting destructor.
public:
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
#endif
#ifdef FABLE_RETAIL_CCREATUREGENERATORDEF_ALLOC
// Opt-in (agent DEF5, 2026-12-06, row 0x004E0513 CCreatureGeneratorDef::Alloc): the static allocator ?Alloc@CCreatureGeneratorDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb).
// Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
};
FABLE_STATIC_ASSERT_AT(13, sizeof(CCreatureGeneratorDef)==0x40);
#endif
