"""mk5.py : the edited tests of C_USED_5 into w/F5/{st,hd}/rebuild/tests (hd = the same tests, the open names of HEAD's objects)"""
import sys,os,shutil; sys.path.insert(0,os.environ['KEEP']); sys.path.insert(0,os.environ['KEEP']+'/used'); from scan import *
N=S+'/lanes/ED2/n1/'; F=S+'/keep/ED6/F5/'
def NR(und,not_):
    assert not [u for u in und if u.startswith('??$')],und
    return 'extern "C" void __cdecl NotReached() { printf("a function ran that no path of this test reaches\\n"); exit(2); }   // the other callees of the row: names only\n'+''.join('#pragma comment(linker, "/alternatename:%s=_NotReached")\n'%u for u in und if u not in not_)
ANON='''namespace {
bool CThingFilter_ShotFiredByThing::operator()(const CThing&) const { NotReached(); return false; }
bool CThingFilter_ViableProjectileAimingTarget::operator()(const CThing&) const { NotReached(); return false; }
}
'''
KNOWN={'_malloc','_free','??2@YAPAXI@Z','??3@YAXPAX@Z','_memmove','_memset','_memcpy','__fltused','??1CAction@NUISystem@@QAE@XZ'}
CASE={'0059d270':('    if (!ok) { std::printf(','    if (!ActionEndIsRight()) ok = 0;\n    if (!ok) { std::printf('),'0059ed42':('    if (!ok) { std::printf(','    if (!ActionEndIsRight()) ok = 0;\n    if (!ok) { std::printf('),
 '0059fee3':('    if (!ok) return 1;','    if (!ActionEndIsRight()) ok = Fail(0, "parameters of a released action");\n    if (!ok) return 1;'),'005eeff2':None,'00803d60':None}
for q,od in(('st',N+'w/F5/o/'),('hd',L7+'w/used/obj/')):
    for a in CASE:
        o=Ob(od+a+'.obj'); t=C()[a]['TestSource']; s=open(W+'rebuild/tests/'+t,encoding='latin1',newline='').read(); cr='\r\n' in s; s=s.replace('\r\n','\n')
        und=sorted({o.sy[i][0] for x in o.sec.values() if not x[0].startswith('.debug') for _,i,_t in x[2] if o.sy[i][2]==0}-KNOWN)
        if a=='005eeff2':
            k=[l for l in s.split('\n') if 'gFail == 0) std::printf' in l]; assert len(k)==1,k; c=(k[0],'    Check(ActionEndIsRight(), "parameters of a released action");\n'+k[0])
        elif a=='00803d60':
            k='int main(){\n'; assert s.count(k)==1; c=(k,open(F+'fov_block.h').read()+NR(und,{'?GFastOneOverSqrtTable@@3PAKA'})+k+' if(!ViewConeIsRight()){std::printf("00803d60_TEST FAIL\\n");return 1;}\n')
        else: c=CASE[a]
        assert s.count(c[0])==1,(a,s.count(c[0])); s=s.replace(*c); b=open(F+'ui_action_end.h').read()
        if a!='0059fee3': b+=NR(und,())
        if a=='005eeff2':
            b+='// The model below has classes with the names of the real ones; they get names of their own here, or the linker would mix the two.\n'+''.join('#define %s ModelOf%s\n'%(x,x) for x in('CTCInventoryAbilities','EHeroAbility','NUISystem','CCountedPointer','CDefPointer','CHeroAbilityDef','CThing','CMainGameComponent','CDefinitionManager'))
            lv='std::vector<long> LevDescription;'; assert s.count(lv)==1; s=s.replace(lv,'std::vector<int> LevDescription; /* not long: vector<long>::operator[] is in the object of the row */')
        if a=='00803d60':
            b=''
        L=s.split('\n'); i=next(i for i,l in enumerate(L) if l.startswith('#include')); s='\n'.join(L[:i])+'\n'+b+'\n'.join(L[i:]); p=N+'w/F5/%s/rebuild/tests/'%q+t; os.makedirs(os.path.dirname(p),exist_ok=True); open(p,'w',encoding='latin1',newline='').write(s.replace('\n','\r\n') if cr else s)
        os.makedirs(N+'w/F5/%s/on'%q,exist_ok=True); shutil.copy(od+a+'.obj',N+'w/F5/%s/on/%s.obj'%(q,a)); print(q,a,len(und),'open names')
