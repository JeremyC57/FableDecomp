"""edit.py [ROW...] : kit E2_COPY_2. Starts from HEAD's text of each row (refuses another one)."""
import os,sys,glob,subprocess
W=os.environ['W'];S=os.environ['S'];os.chdir(W);P='FABLE_RETAIL_CCOUNTEDPOINTER_'
DD=P+'DELETEDATA_DECL_ONLY';RS=P+'RESET_DECL_ONLY';CT=P+'CALLED_CTOR'
M={ # row: [(macro, note)]
'00413c50':[(RS,'Reset<CConsole> is 0x00413520')],
'004350d0':[(RS,'Reset<CDisplayViewManager> is 0x00436CC0')],
'004a6550':[(RS,'Reset is 0x004AB300, 0x004AB370, 0x004A9A10, 0x004AE650 (CAtmosProcess, CScriptInfoManager, CQuestManager, CMusicManager)')],
'004b4590':[(RS,'Reset<CGameScriptThingManager> is 0x004BB9D0')],
'004ff080':[(RS,'Reset<CMap> is 0x0050FAA0')],
'00664490':[(RS,'Reset<CCreatureActionBase> is 0x00668D90')],
'006faa90':[(RS,'Reset<NAnimationEvents::CManager> is 0x006FD460')],
'00969ae0':[(RS,'Reset<CCreatureActionBase> is 0x00668D90')],
'00717710':[(CT,'the constructor of CCountedPointer<CModeBase> is 0x00718A00')],
'007a9b10':[(CT,'the constructor of CCountedPointer<CScriptModuleBase> is 0x005ED270')],
'0072a090':[(DD,'DeleteData<CScriptModuleBase> is 0x005ECF50')],
'00697c60':[(DD,'DeleteData<CScriptModuleBase> is 0x005ECF50')],
'008320c0':[(DD,'DeleteData<CAIBrain> is 0x00834A10')],
'005424b0':[(DD,'DeleteData<CFontBank> is 0x00419028')],
'00550010':[(DD,'DeleteData<CFontBank> is 0x00419028')],
'00550020':[(DD,'DeleteData<CFontBank> is 0x00419028')],
'00786700':[(DD,'DeleteData<C3DSkeletalMorphParameter> is 0x00786A30'),(RS,'Reset<CSkeletalMorphResourceManager> is 0x004A9A80')],
'007a1b20':[('FABLE_RETAIL_CPARTICLEUPDATEPARAMETERS_UPDATE_DECL_PASS26','CParticleUpdateParameters::Update is 0x0076C750')],
'008e72d0':[(DD,'DeleteData<CCreatureActionBase> is 0x00668610')],
'0097dcb0':[(DD,'DeleteData<CCreatureActionBase> is 0x00668610')]}
BODY='004c7e90 0084dc10 00855260 008af6e0 00951430 00952890'.split()
def rep(t,a,b): assert t.count(a)==1,(a[:60],t.count(a)); return t.replace(a,b)
def h_009130d0(t):
    i=t.index('bool CAIStateGroup_FlyingThingBase::GetRandomFlightPos('); j=t.index('    return true;\n}\n',i)+len('    return true;\n}\n')
    return t[:i]+'// GetRandomFlightPos is 0x00912700, another landed row: only declared here.\n'+t[j:]
def h_0097dcb0(t): return rep(t,'''class CIntelligentPointer<const CThing> : public CBaseIntelligentPointer { public:
    virtual void v00();
''','''class CIntelligentPointer<const CThing> : public CBaseIntelligentPointer { public:
''')
def h_008e72d0(t):   # RS3 F_CAnimFilterBase: the hunk for this row, applied by git
    import tempfile
    d=tempfile.mkdtemp(dir=os.environ['L']); f='rebuild/src/compiled/00/8e/NCreatureModeCModeIntangible_CModeIntangible_008e72d0.cpp'
    os.makedirs(d+'/'+os.path.dirname(f)); open(d+'/'+f,'w').write(t)
    subprocess.run(['patch','-s','-p1','-d',d,'-i',os.path.dirname(os.path.abspath(__file__))+'/RS3_008e72d0.diff'],check=True); return open(d+'/'+f).read()
def rs4(a): return open(S+'/research/RS4/proven/%s.cpp'%a,encoding='utf-8').read().replace('\r\n','\n')
OUT={'00855260','008e72d0'}   # not in this kit: see STATE_ED2.md
ALL=sorted((set(M)|set(BODY)|{'009130d0'})-OUT)
if __name__=='__main__':
  for a in sys.argv[1:] or ALL:
    f=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a); assert len(f)==1; f=f[0]
    hb=subprocess.run(['git','show','HEAD:'+f],capture_output=True).stdout.decode(); now=open(f,'rb').read().decode(); crlf='\r\n' in now
    assert now.replace('\r\n','\n')==hb.replace('\r\n','\n'),a+' differs from HEAD'; t=now.replace('\r\n','\n')
    if a in BODY:
        assert not subprocess.run(['git','diff','--name-only','83b8c40e2a','HEAD','--',f],capture_output=True,text=True).stdout,a+' changed since the snapshot'
        n=rs4(a)
        if a=='00855260': n=rep(n,'\n    \n','\n') if n.count('\n    \n')==1 else n
    else:
        n=t
        if a in M:
            q=t.split('\n'); p=rs4(a).split('\n'); i=[k for k,(x,y) in enumerate(zip(q,p)) if x!=y][0]; assert p[i].startswith('#define FABLE')
            if i==0: i=min(k for k,x in enumerate(q) if x.startswith(('#include','#define FABLE')))
            for m,note in reversed(M[a]):
                assert '#define '+m not in t; q.insert(i,'#define %s   // only declared: %s'%(m,note))
            n='\n'.join(q)
        if 'h_'+a in globals(): n=globals()['h_'+a](n)
    open(f,'wb').write((n.replace('\n','\r\n') if crlf else n).encode())
  print('edited',len(sys.argv[1:] or ALL))
