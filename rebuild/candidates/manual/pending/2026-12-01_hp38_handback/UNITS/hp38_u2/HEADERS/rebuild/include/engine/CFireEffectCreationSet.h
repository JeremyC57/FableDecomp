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
#ifdef FABLE_RETAIL_CFIREEFFECTCREATIONSET_CTOR
    // Opt-in (HP38, F569-4, row 0x004E284B): Ego_r.pdb / FableWin.pdb ??0CFireEffectCreationSet@@QAE@XZ, out of line in retail (0x004E0A05).
    // Declaration only.
    CFireEffectCreationSet();                                            // 0x004E0A05
    virtual ~CFireEffectCreationSet();                                   // 0x004E0A1F (FableWin.pdb; declaration only: keeps the map dtor out of the ctor TU)
#endif
    TContainmentMap ContainmentMap;
};
#endif
