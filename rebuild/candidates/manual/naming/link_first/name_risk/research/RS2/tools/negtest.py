"""negtest.py: deliberate mistakes; every line must say FOUND. Run after `verify.py pick`."""
import os,re,shutil,pickle,clp,ct
R=clp.R; N=R+'neg'; bad=0
P=pickle.load(open(R+'pick.pkl','rb'))
def say(what,hit,note=''):
    global bad; bad+=not hit; print('FOUND ' if hit else 'MISSED',what,'|',str(note)[:230])
def ovl(f):
    shutil.rmtree(N,ignore_errors=True); shutil.copytree(R+'ov',N); p=N+'/engine/CCombatActionBase.h'; t=open(p).read(); u=f(t); assert u!=t; open(p,'w').write(u)
def tab(a,inc=N,new=None,text=None):
    return clp.judge(a,text or P[a][1] or open(ct.path(a),errors='replace').read(),'neg',(inc,),new)
import rowfix2 as F
# a row that needs only the header edit and whose table (class below CCombatActionBase) inherits the four slots changed below
Q=('IsVitalStrike@CCombatActionBase','IsMeleeFlourish@CCombatActionBase','GetTotalTimeSeconds@CCombatActionBase')
C={a for t,x in clp.DB['tables'].items() if t in clp.TR and all(any(q in (s[2] or '') for s in clp.TR[t]['slots']) for q in Q) for a in x['emit']}
H=min(a for a in C if a in P and P[a][0]=='header')
z=tab(H,R+'ov'); say('control: '+H+' right with the real overlay',clp.good(z),z['own'])
D=lambda t:re.findall(r'^    virtual [^\n]*;\n',t,re.M)
def swap(t):
    l=[x for x in D(t) if ' GetNextPos(' in x][0]; k=[x for x in D(t) if ' IsToUseRotationInAnimation(' in x][0]
    return t.replace(l,'@1').replace(k,l).replace('@1',k)
ovl(swap); z=tab(H); say('two new virtual functions swapped in CCombatActionBase',not clp.good(z),[v for v in z['tabs'].values() if v!='right'][:1])
def drop(t): l=[x for x in D(t) if 'GetTotalTimeSeconds' in x][0]; return t.replace(l,'')
ovl(drop); z=tab(H); say('override GetTotalTimeSeconds dropped',not clp.good(z),[v for v in z['tabs'].values() if v!='right'][:1])
def pure(t): l=[x for x in D(t) if 'IsVitalStrike' in x][0]; return t.replace(l,l.replace(';',' = 0;'))
ovl(pure); z=tab(H); say('real slot declared pure',not clp.good(z),[v for v in z['tabs'].values() if v!='right'][:1] or z['msg'])
def acc(t): l=[x for x in D(t) if 'IsVitalStrike' in x][0]; return t.replace(l,l.replace('IsVitalStrike() const','IsVitalStrike()'))
ovl(acc); z=tab(H); say('const lost',not clp.good(z),[v for v in z['tabs'].values() if v!='right'][:1] or z['msg'])
f=[a for a,v in P.items() if v[0]=='fix2' and '??0CTC' in (v[2] or '') and ') { }' not in v[1] and re.search(r'virtual CCharString GetClassTypeName',v[1])][0]
t=P[f][1]; say('own function changed by one statement in '+f,not clp.judge(f,re.sub(r'\n\}\s*$','\n    *(volatile char*)this = 1;\n}\n',t.rstrip()+'\n'),'neg')['own'].startswith('same'))
t2=t.replace('virtual CCharString GetClassTypeName','virtual CCharString GetClassTypeNam'); z=clp.judge(f,t2,'neg'); say('override misspelled in '+f,not clp.good(z),list(z['tabs'].values())[:1])
g=[a for a,v in P.items() if v[0]=='del'][:2]
if len(g)==2: z=clp.judge(g[0],P[g[1]][1],'neg',new=P[g[1]][2]); say('deleting destructor of another class put at '+g[0],not clp.good(z),z['own'])
if g: z=clp.judge(g[0],P[g[0]][1],'neg',new=P[g[0]][2].replace('@@UAE','X@@UAE')); say('wrong new name',not clp.good(z),z['own'])
u=[a for a,v in P.items() if v[0]=='fix2' and 'BCObserver' in str(clp.DB['tables'].keys()) and '@NUISystem@@' in (v[2] or '')]
for a in u:
    z=clp.judge(a,P[a][1],'neg')
    if '6BCActionParam' in z['own']:
        ob=clp.L.Obj(open(f'{R}cl/{a}.neg.obj','rb').read()); old=clp.L.Obj(open(f"{clp.S}/lanes/LK2/lp4/obj/{a}.obj",'rb').read())
        for k,s in list(ob.syms.items()):
            if s[0].startswith('??_7') and '6BCActionParam' in s[0]: ob.syms[k]=(s[0].replace('6BCActionParam','6BCObserver'),)+tuple(s[1:])
        say('table of another base stored in '+a,not clp.own(a,ob,old).startswith('same'),clp.own(a,ob,old)); break
import ren
x=ren.load(); a=next(iter(x[1])); s=x[1][a]['slots']; say('row name against slot name (ren.BL)',ren.BL('?A@B@@QAEXXZ')!=ren.BL('?A@B@@UAEXXZ') and ren.BL('??_EB@@UAEPAXI@Z')==ren.BL('??_GB@@UAEPAXI@Z'))
print('missed',bad)
