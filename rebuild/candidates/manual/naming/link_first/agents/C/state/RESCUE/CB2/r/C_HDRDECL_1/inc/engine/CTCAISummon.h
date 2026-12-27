#ifndef FABLE_ENGINE_CTCAISUMMON_H
#define FABLE_ENGINE_CTCAISUMMON_H
#include "engine/CTCBase.h"
#include "engine/CDefPointer.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CSummonDef.h"
#include "stlport/fable_containers.h"
class CTCAISummon : public CTCBase {
    static std::list<CIntelligentPointer<CThing> > AllSummonedCreatures;
    CDefPointer<const CSummonDef> PSummonDef;
    std::list<CIntelligentPointer<CThing> > MySummonedCreatures;
    long LastSummonTick;
public:
    const CSummonDef& GetSummonDef() const { return *PSummonDef.Get(); }
    long GetNumberCanSummon() const;
    long SummonCreatures(const C3DVector* summonCentre);
#ifdef FABLE_RETAIL_CTCAISUMMON_GETNUMBERMYSUMMONLIMIT
    // Opt-in (row 0x007FDE60, which defines it): Ego_r.pdb 0x007F9150 + FableWin.pdb 0x02794C50 ?GetNumberMySummonLimit@CTCAISummon@@QBEJXZ.
    // Declaration only: no layout change.
    long GetNumberMySummonLimit() const;                                 // 0x007FDE60
#endif
};
FABLE_STATIC_ASSERT_AT(18, sizeof(CTCAISummon)==0x18);
#endif
