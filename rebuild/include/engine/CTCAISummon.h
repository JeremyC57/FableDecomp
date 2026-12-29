#ifndef FABLE_ENGINE_CTCAISUMMON_H
#define FABLE_ENGINE_CTCAISUMMON_H
#include "engine/CTCBase.h"
#include "engine/CDefPointer.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CSummonDef.h"
#include "stlport/fable_containers.h"
#ifdef FABLE_RETAIL_VT_CTCAISUMMON
class CCharString; class C3DVector; enum ETCInterfaceType;
#endif
class CTCAISummon : public CTCBase {
#ifdef FABLE_RETAIL_VT_CTCAISUMMON
// Off by default. Every virtual function of the class, in the order of the FableWin.pdb class record. Declarations only.
public:
    CTCAISummon(CThing &);
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void OnInitialActivate();
    virtual void FrameUpdate();
    virtual bool HasFrameUpdate() const;
private:
#endif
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
#ifdef FABLE_RETAIL_CTCAISUMMON_GETALLSUMMONEDCREATURES_DECL
    // Opt-in (row 0x0080F240, which calls it): public static in Ego_r.pdb and FableWin.pdb. Declaration only.
    static std::list<CIntelligentPointer<CThing> >& FABLE_FASTCALL GetAllSummonedCreatures();   // 0x007FDEB0
#endif
};
FABLE_STATIC_ASSERT_AT(18, sizeof(CTCAISummon)==0x18);
#endif
