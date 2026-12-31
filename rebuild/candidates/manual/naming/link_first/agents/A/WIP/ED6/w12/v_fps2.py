import os,glob,re
W=os.environ['S']+'/lanes/ED2/snap/'; HE='#define FABLE_RETAIL_CMAINGAMECOMPONENT\n%s#include "engine/CMainGameComponent.h"\n'; F='CMainGameComponent::GetConstantFPS()'; X='#define FABLE_RETAIL_CMAINGAMECOMPONENT_CONVERTSECONDSTOWF\n'
def V(a):
    t=open(glob.glob(W+'rebuild/src/compiled/*/*/*_%s.cpp'%a)[0],encoding='latin1',newline='').read().replace('\r\n','\n'); r={'head':t}
    ln=re.search(r'^extern long g_[fF]ramesPerSecond;.*\n',t,re.M)[0]; g=re.search(r'g_[fF]ramesPerSecond',ln)[0]
    def mk(n,*subs,sw=''):
        b=t.replace(ln,HE%sw)
        for o,q in subs: assert o in b,(n,o); b=b.replace(o,q)
        i=b.index(HE%sw)+20; r[n]=b[:i]+b[i:].replace(g,F)
    if a=='0075aec0':
        S1='    Simulate(1.0f / (float)%s);\n'%g
        mk('local',(S1,'    float time = 1.0f / %s;\n    Simulate(time);\n'%F))
        mk('localc',(S1,'    const float time = 1.0f / %s;\n    Simulate(time);\n'%F))
        mk('block',(S1,'    {\n        float time = 1.0f / %s;\n        Simulate(time);\n    }\n'%F))
        T=('    matrix.TransformVector(offset);\n    SetPosition(Body.CurrentConfig.CMPosition - offset);\n')
        mk('local_ori',(S1,'    float time = 1.0f / %s;\n    Simulate(time);\n    const CMatrix3x4& orientation = Body.CurrentConfig.Orientation;\n    const C3DVector& position = Body.CurrentConfig.CMPosition;\n'%F),('Body.CurrentConfig.Orientation.Get','orientation.Get'),('SetPosition(Body.CurrentConfig.CMPosition - offset)','SetPosition(position - offset)'))
        mk('pos_ori',(S1,'    float time = 1.0f / %s;\n    Simulate(time);\n    const C3DVector& position = Body.CurrentConfig.CMPosition;\n    const CMatrix3x4& orientation = Body.CurrentConfig.Orientation;\n'%F),('Body.CurrentConfig.Orientation.Get','orientation.Get'),('SetPosition(Body.CurrentConfig.CMPosition - offset)','SetPosition(position - offset)'))
    if a=='006d8580':
        A='            ExperienceMultiplierParam -= GetActiveComboMultiplierData().ExperienceMultiplierParamDecayDeltaPerSecond / %s;\n'%g
        D='            const CComboMultiplierData& data = GetActiveComboMultiplierData();\n'
        ref=D+'            float decay = data.ExperienceMultiplierParamDecayDeltaPerSecond / %s;\n            ExperienceMultiplierParam -= decay;\n'%F
        ref2=D+'            ExperienceMultiplierParam -= data.ExperienceMultiplierParamDecayDeltaPerSecond / %s;\n'%F
        dl='            float decay = GetActiveComboMultiplierData().ExperienceMultiplierParamDecayDeltaPerSecond / %s;\n            ExperienceMultiplierParam -= decay;\n'%F
        C1=('last->_M_data.Frame - (long)(g_FramesPerSecond * -3.0f)','last->_M_data.Frame + cull')
        fr='    long frame = GetWorld().GetFrame();\n'
        for n,x in (('ref_decay',ref),('ref',ref2),('decay',dl)):
            mk(n,(A,x)); mk(n+'_cull',(A,x),C1,(fr,fr+'    long cull = (long)(%s * 3.0f);\n'%F)); mk(n+'_wf',(A,x),C1,(fr,fr+'    long cull = CMainGameComponent::ConvertSecondsToWF(3.0f);\n'),sw=X)
    if a=='008c6db0':
        old='(float)(long)(float)'+g
        mk('mul',(old,'(float)(long)(%s * 1.0f)'%F)); mk('plain',(old,'(float)(long)(float)'+F)); mk('one',(old,'(float)(long)(1.0f * %s)'%F))
        st='            direction = velocity * %s + PTarget->GetPos() - pos;\n'%old
        mk('frames',(st,'            long frames = (long)(%s * 1.0f);\n            direction = velocity * (float)frames + PTarget->GetPos() - pos;\n'%F))
        mk('sec',(st,'            float seconds = 1.0f;\n            direction = velocity * (float)(long)(%s * seconds) + PTarget->GetPos() - pos;\n'%F))
        vl='            C3DVector velocity = PTarget->GetPhysicsTC()->Position - PTarget->GetPhysicsTC()->OldPosition;\n'
        mk('vecs',(st,'            C3DVector targetPos = PTarget->GetPos() + velocity * (float)(long)(%s * 1.0f);\n            direction = targetPos - pos;\n'%F))
        mk('vecs2',(st,'            C3DVector targetPos = velocity * (float)(long)(%s * 1.0f) + PTarget->GetPos();\n            direction = targetPos - pos;\n'%F))
    if a=='0057cb7e':
        O=re.search(r'        long fps = .*?\+ CWorld::GetFrame\(\);\n',t,re.S)[0]; M='GetHeroStatsDef()->MinSecondsToVomit'; Z='GetHeroStatsDef()->MaxSecondsToVomit'
        G='GFRandom(1 + %s - %s, GetPWorldSeed())'%(Z,M)
        RF=lambda q:q
        U=[('GetHeroStatsDef()->BeerReservoirDrainRate','GetHeroStatsDef().BeerReservoirDrainRate'),('GetHeroStatsDef()->VomitSoberAmount','GetHeroStatsDef().VomitSoberAmount'),('GetHeroStatsDef()->M','GetHeroStatsDef().M'),('const CHeroStatsDef* GetHeroStatsDef() const { return GetDefinitionManager().PHeroStatsDef; }','const CHeroStatsDef& GetHeroStatsDef() const { return *GetDefinitionManager().PHeroStatsDef; }')]
        mk('refdef',*U)
        TS='g_DrunkennessSoberRate * GetConstWorld()->PGameTimeManager->TimeStep * 24.0f / %s'%g
        L1='        float drain = GetHeroStatsDef()->BeerReservoirDrainRate / %s;\n'%g; L2='        Drunkenness -= GetHeroStatsDef()->VomitSoberAmount / %s;\n'%g; L0='    Drunkenness -= '+TS+';\n'
        N0='    const CGameTimeManager& time_manager = *GetConstWorld()->PGameTimeManager;\n    Drunkenness -= g_DrunkennessSoberRate * time_manager.TimeStep * 24.0f / %s;\n'%F
        N1='        const CHeroStatsDef& def = *GetHeroStatsDef();\n        float drain = def.BeerReservoirDrainRate / %s;\n'%F
        N2='    {\n        const CHeroStatsDef& def = *GetHeroStatsDef();\n        Drunkenness -= def.VomitSoberAmount / %s;\n    }\n'%F
        mk('n1',(L1,N1)); mk('n2',(L2,N2)); mk('n0',(L0,N0)); mk('n12',(L1,N1),(L2,N2)); mk('n012',(L0,N0),(L1,N1),(L2,N2))
        mk('orig',(O,'        FrameToVomit = CWorld::GetFrame() + %s * (%s + %s);\n'%(F,M,G)))
        mk('orig_rev',(O,'        FrameToVomit = CWorld::GetFrame() + %s * (%s + %s);\n'%(F,G,M)))
        mk('fps_first',(O,'        FrameToVomit = %s * (%s + %s) + CWorld::GetFrame();\n'%(F,M,G)))
        mk('wrapped',(O,'        FrameToVomit = (%s + %s) * %s + CWorld::GetFrame();\n'%(M,G,F)))
    return r
