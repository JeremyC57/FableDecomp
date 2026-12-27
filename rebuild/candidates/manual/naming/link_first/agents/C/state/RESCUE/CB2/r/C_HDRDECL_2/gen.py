import os,re
G='/tmp/claude-0/s/912842151751/scratchpad/wt_cb2_g/rebuild/include/engine/'; R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_HDRDECL_2/'
def ed(h,*prs):
    t=open(G+h).read()
    for a,b in prs:
        assert t.count(a)==1,(h,a,t.count(a)); t=t.replace(a,b)
    open(R+'inc/engine/'+h,'w').write(t)
def opt(m,txt): return f'#ifdef {m}\n{txt}#endif\n'
a='protected:\n    bool IsStillRunnable();                                              // 0x0095A420 ?IsStillRunnable@CAIStateGroup_HoverHornetQueen@@IAE_NXZ\n    void Attack();\n'
ed('CAIStateGroup_HoverHornetQueen.h',(a,opt('FABLE_RETAIL_CAISTATEGROUP_HOVERHORNETQUEEN_ONREPLACE','''public:
    // Opt-in (rows 0x0095AB30 and 0x0095AA00, which define them; with _ATTACK_PASS23): Ego_r.pdb + FableWin.pdb
    // ?OnReplace@CAIStateGroup_HoverHornetQueen@@UAEXXZ (0x0097FC70 / 0x02C10820; the override of slot 10 of the retail vftable 0x0128D484)
    // and ?ClearUpBabies@CAIStateGroup_HoverHornetQueen@@IAEXXZ (0x0097FAB0 / 0x02C125C0). Declarations only: no layout change, no new slot.
    virtual void OnReplace();                                            // 0x0095AB30
protected:
    void ClearUpBabies();                                                // 0x0095AA00
''')+a))
a='    virtual ~CEngineSceneMap();\n'
ed('CEngineSceneMap.h',(a,'#ifndef FABLE_RETAIL_CENGINESCENEMAP_IMPLICIT_DTOR   // opt-in (rows 0x00B94BF0, 0x00B98560): the implicit destructor (Ego_r.pdb, FableWin.pdb: compiler-generated)\n'+a+'#endif\n'))
a='    ~CEngineMap();\n'
ed('CEngineMap.h',(a,a+opt('FABLE_RETAIL_CENGINEMAP_LOCALDETAILCACHEMAP_ACCESS','''    // Opt-in (row 0x00B59800, which has both expanded): FableWin.pdb + Ego_r.pdb ?GetLocalDetailCacheMap@CEngineMap@@QBEPAVCLocalDetailCacheMap@@XZ
    // and ?SetLocalDetailCacheMap@CEngineMap@@QAEXPAVCLocalDetailCacheMap@@@Z (public). No layout change.
    CLocalDetailCacheMap* GetLocalDetailCacheMap() const { return LocalDetailCacheMap; }
    void SetLocalDetailCacheMap(CLocalDetailCacheMap* map) { LocalDetailCacheMap = map; }
''')))
a='class CLocalDetailCacheMap {\npublic:\n'
ed('CLocalDetailCacheMap.h',(a,a+opt('FABLE_RETAIL_CLOCALDETAILCACHEMAP_CTOR_DECL','''    // Opt-in (row 0x00B59800, which calls it): Ego_r.pdb / FableWin.pdb ??0CLocalDetailCacheMap@@QAE@PAVCEngineMap@@@Z, out of line in retail
    // at 0x00BDEFC0 (landed with that leaf). Declaration only; no layout change.
    CLocalDetailCacheMap(CEngineMap* map);                               // 0x00BDEFC0
''')))
a='    virtual unsigned long PeekSceneFilterFlags() const;\n'
ed('CEngineLocalDetailGenerator.h',(a,a+opt('FABLE_RETAIL_CENGINELOCALDETAILGENERATOR_CREATEMAP','''    // Opt-in (row 0x00B59800, which defines it): Ego_r.pdb / FableWin.pdb ?CreateMap@CEngineLocalDetailGenerator@@QAEXPAVCEngineMap@@@Z (public).
    // Declaration only: no layout change.
    void CreateMap(class CEngineMap* map);                               // 0x00B59800
''')))
a='    virtual bool SetEffectQuality(const CEngineVideoOptionsDef& def);    // slot 13 0x00B6D6A0\n'
ed('CEngineWaterRenderer.h',(a,a+opt('FABLE_RETAIL_CENGINEWATERRENDERER_SETSEABODYTORENDER_INLINE','''    // Opt-in (row 0x00B23F00 CEngine::SetSeaBodyToRender, which has it expanded): Ego_r.pdb / FableWin.pdb
    // ?SetSeaBodyToRender@CEngineWaterRenderer@@QAEXVCCharString@@@Z (public). No layout change.
    void SetSeaBodyToRender(CCharString name) { RequestedSeaBodyID = name; }
''')))
for cls,dt,ga in (('CActionPlayAnimation','0x00905070','0x009034F0'),('CActionPlayCombatAnimation','0x009050A0','0x00903590')):
    a='    virtual ~%s();\n'%cls; M='FABLE_RETAIL_NTCSCRIPTEDCONTROL_'+cls.upper()+'_IMPLICIT_DTOR'
    ed('NTCScriptedControl_%s.h'%cls,(a,'''#ifndef %s
%s#else
    // Opt-in (row %s, the constructor, which emits the class table and with it `scalar deleting destructor' %s):
    // Ego_r.pdb and FableWin.pdb mark ~%s as compiler generated, so it is not declared. The base keeps the slot; no layout change.
#endif
'''%(M,a,ga,dt,cls)))
# plain static asserts keep the line number they have at HEAD (it is part of a name in the objects)
for h in os.listdir(R+'inc/engine'):
    o=open(G+h).read().split('\n'); p=R+'inc/engine/'+h; t=open(p).read().split('\n')
    oi=[i for i,l in enumerate(o,1) if re.match(r'\s*FABLE_STATIC_ASSERT\(',l)]; ti=[i for i,l in enumerate(t) if re.match(r'\s*FABLE_STATIC_ASSERT\(',l)]
    assert len(oi)==len(ti),h
    for i,j in zip(oi,ti):
        assert o[i-1]==t[j]
        if i!=j+1: t[j]=t[j].replace('FABLE_STATIC_ASSERT(','FABLE_STATIC_ASSERT_AT(%d, '%i,1); print('pinned',h,i)
    open(p,'w').write('\n'.join(t))
