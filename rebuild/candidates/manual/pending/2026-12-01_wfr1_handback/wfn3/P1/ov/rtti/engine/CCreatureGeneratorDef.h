#ifndef FABLE_ENGINE_CCREATUREGENERATORDEF_H
#define FABLE_ENGINE_CCREATUREGENERATORDEF_H
#include "engine/CSubDefClassBase.h"
#include "engine/CDefString.h"
#include "stlport/fable_containers.h"
class CPersistContext;
class CCreatureGeneratorDef : public CSubDefClassBase {
public:
    std::vector<long> RandomEffects;
    CDefString RandomSoundCriteria;
    long SecondsBetweenEffects;
    long SecondsBetweenSoundEffects;
#ifdef FABLE_RETAIL_CCREATUREGENERATORDEF_VIRTUAL_DECLS
    // Opt-in (wfn3 F-B1-4, row 0x004E0529 the scalar deleting destructor): declarations only, no layout change. The overrides retail's
    // vftable 0x01241384 holds in slots 18-20 (rtti-vtables-full.tsv), in the base-class spellings; without them the class is abstract
    // and VC7.1 cannot emit its vftable / deleting destructor.
public:
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
#endif
};
FABLE_STATIC_ASSERT(sizeof(CCreatureGeneratorDef)==0x40);
#endif
