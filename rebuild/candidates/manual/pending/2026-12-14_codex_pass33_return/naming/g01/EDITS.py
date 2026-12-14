import sys,os; sys.path.insert(0,os.environ['S']+'/naming/tools'); from medit import *
G=os.environ['S']+'/naming/g01'
# 006ca400
t=landed('006ca400')
t=sub(t,'COpinionReactionManager::AttachOpinionSource(CThing*, const CCharString&, CTCOpinionSource**) @ 0x00700780','COpinionReactionManager::AttachOpinionSource(CThing&, const CCharString&, CTCOpinionSource**) const @ 0x00700780')
t=sub(t,'bool AttachOpinionSource(CThing* thing, const CCharString& name, CTCOpinionSource** ppSource);','bool AttachOpinionSource(CThing& thing, const CCharString& name, CTCOpinionSource** ppSource) const;')
t=sub(t,'->AttachOpinionSource(thing, name, &source)','->AttachOpinionSource(*thing, name, &source)')
t=leafline(t,'?SetTitle@CTCHero@@QAEXJ@Z')
put(G,'006ca400',t)
# 00890a20 / 00890a80
for a in ('00890a20','00890a80'):
    t=landed(a)
    for n in ('COpinionReactionManager','CThing','CTCOpinionSource'): t=destandin(t,n)
    t=sub(t,'bool AttachOpinionSource(CThing* thing, const CCharString& name, CTCOpinionSource** ppSource);','bool AttachOpinionSource(CThing& thing, const CCharString& name, CTCOpinionSource** ppSource) const;')
    t=sub(t,'void ClearOpinionSource(CThing* thing, bool flag);','void ClearOpinionSource(CThing& thing, bool flag);')
    if a=='00890a20':
        t=sub(t,'AttachOpinionSource(CThing*, const CCharString&, CTCOpinionSource**) @ 0x00700780','AttachOpinionSource(CThing&, const CCharString&, CTCOpinionSource**) const @ 0x00700780')
        t=sub(t,'->AttachOpinionSource(t, name, 0)','->AttachOpinionSource(*t, name, 0)')
    else: t=sub(t,'->ClearOpinionSource(t, flag)','->ClearOpinionSource(*t, flag)')
    t=leafline(t,{'00890a20':'?EntitySetAsOpinionSource@CGameScriptInterface@@UBEXABVCScriptThing@@ABVCCharString@@@Z','00890a80':'?EntityUnsetAsOpinionSource@CGameScriptInterface@@UBEXABVCScriptThing@@_N@Z'}[a])
    put(G,a,t)
# 00784690: the enum is nested in the class (both PDBs: W4EBoastingCrowdState@1@)
t=landed('00784690')
t=sub(t,'enum EBoastingCrowdState { BOASTING_CROWD_STATE_NONE };\nclass CTCCreatureGroupBoastingCrowd {\npublic:\n','class CTCCreatureGroupBoastingCrowd {\npublic:\n    enum EBoastingCrowdState { BOASTING_CROWD_STATE_NONE };   // nested (both PDBs: W4EBoastingCrowdState@1@)\n')
t=leafline(t,'?OnHeroEnterBoastingArea@CTCCreatureGroupBoastingCrowd@@QAEXXZ')
put(G,'00784690',t)
# 00784260
t=landed('00784260')
t=sub(t,'// CTCCreatureGroupBoastingCrowd::EnterCrowdState(long state) --','// CTCCreatureGroupBoastingCrowd::EnterCrowdState(EBoastingCrowdState state) --')
t=sub(t,'// Leaf: EnterCrowdState\n','// Leaf: ?EnterCrowdState@CTCCreatureGroupBoastingCrowd@@AAEXW4EBoastingCrowdState@1@@Z\n')
t=sub(t,'// ClearOpinionSource @ 0x007008C0 / AddOpinionSource @ 0x00700780,','// ClearOpinionSource @ 0x007008C0 / AttachOpinionSource @ 0x00700780,')
t=sub(t,'CTCHeroOpinionDeedLog::RemoveDeed @ 0x006C5920','CTCHeroOpinionDeedLog::RemoveDeedStillSearchingForWitnesses @ 0x006C5920')
t=sub(t,"""struct COpinionSourceParams {                                // 4 bytes, left uninitialised (retail homes it in the dead lookup-key slot)
    long Reserved;
    COpinionSourceParams() { }
};
class COpinionReactionManager { public:
    void ClearOpinionSource(CThing* source, bool immediately);   // 0x007008C0
    bool AddOpinionSource(CThing* source, const CCharString& name, const COpinionSourceParams& params);   // 0x00700780
""","""class CTCOpinionSource;
class COpinionReactionManager { public:
    void ClearOpinionSource(CThing& source, bool immediately);   // 0x007008C0
    bool AttachOpinionSource(CThing& source, const CCharString& name, CTCOpinionSource** ppSource) const;   // 0x00700780 (both PDBs; the out pointer is left uninitialised: retail homes it in the dead lookup-key slot)
""")
t=sub(t,'    void RemoveDeed(long handle);','    void RemoveDeedStillSearchingForWitnesses(long handle);')
t=sub(t,'    void EnterCrowdState(long state);\n','    enum EBoastingCrowdState { EBCS_FORCE_LONG = 0x7fffffff };   // nested (both PDBs: W4EBoastingCrowdState@1@); the states stay the landed numbers\nprivate:\n    void EnterCrowdState(EBoastingCrowdState state);\n')
t=sub(t,'void CTCCreatureGroupBoastingCrowd::EnterCrowdState(long state)','void CTCCreatureGroupBoastingCrowd::EnterCrowdState(EBoastingCrowdState state)')
t=sub(t,'manager->ClearOpinionSource(PHero.Get(), true);','manager->ClearOpinionSource(*PHero.Get(), true);')
t=sub(t,'log->RemoveDeed(CurrentOpinionDeedHandle);','log->RemoveDeedStillSearchingForWitnesses(CurrentOpinionDeedHandle);')
t=sub(t,'        if (manager->AddOpinionSource(PHero.Get(), sourceName, COpinionSourceParams()))','        CTCOpinionSource* attached;\n        if (manager->AttachOpinionSource(*PHero.Get(), sourceName, &attached))')
put(G,'00784260',t)
