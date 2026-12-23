#ifndef FABLE_ENGINE_CFIREEFFECTCREATIONSET_H
#define FABLE_ENGINE_CFIREEFFECTCREATIONSET_H
#include "engine/CInitBaseClass.h"
#include "engine/CDefString.h"
#include "stlport/fable_map.h"
template<class T> class CCompareDefString {
public:
    bool operator()(const CDefString& a, const CDefString& b) const { return a.TablePos < b.TablePos; }
};
class CFireEffectCreationSet : public CInitBaseClass {
public:
    typedef std::map<CDefString, long, CCompareDefString<long> > TContainmentMap;
    TContainmentMap ContainmentMap;
#ifdef FABLE_RETAIL_CFIREEFFECTCREATIONSET_CTOR_DECL
    // Opt-in (B6, B_TREE_DTOR_1): the default constructor ??0CFireEffectCreationSet@@QAE@XZ, declared only: row 0x004E0A05 defines it and its
    // callers call that copy (0x004E285C and 0x004E59F7 `call 0x004E0A05`). No layout change.
    CFireEffectCreationSet();                                            // 0x004E0A05
#endif
#ifdef FABLE_RETAIL_CFIREEFFECTCREATIONSET_DTOR_DECL
    // Opt-in (B6, B_TREE_DTOR_1): the destructor declared only, for a row whose object must hold no copy of it (row 0x004E0A1F has the
    // compiler-generated one). CInitBaseClass declares it virtual already, so no layout change.
    virtual ~CFireEffectCreationSet();                                   // 0x004E0A1F
#endif
};
#endif
