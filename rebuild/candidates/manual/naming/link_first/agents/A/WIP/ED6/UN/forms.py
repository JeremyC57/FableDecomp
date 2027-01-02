"""forms.py KIT OBJDIR : why a generated test does not fit: for every row that keeps its old test, its length and callees against the form that was tried. A row that matches the form in both and still fails is printed as UNEXPLAINED and the script ends with 1.
Also the old copy tests that are replaced: how many different texts they are when addresses and class names are taken out (one address of each)"""
import sys,os,re,glob,collections; k,FR=sys.argv[1:3]; sys.argv=['x']; sys.path.insert(0,os.environ['KEEP']); sys.path.insert(0,os.environ['KEEP']+'/used'); from scan import *; import importlib.util as iu
sp=iu.spec_from_file_location('ut','w/UN/unit_test_gen.py'); ut=iu.module_from_spec(sp); sp.loader.exec_module(ut)
LEN={'sdtor':{30},'sdtor1':{40},'Alloc':{145},'Alloc1':{153},'ctor':{34},'GetParentScript':{4},'empty':{1,3}}; CAL={'sdtor':({'??1CEntityScriptBase','??3'},{'??1CScriptBase','??3'}),'ctor':({'??0CScriptBase'},),'empty':(set(),),'Alloc':({'??2','??0CScriptThing','?DeleteData'},)}
T=[l.rstrip('\n').split('\t') for l in open('w/UN/%s/TESTS.tsv'%k)]; U={a:l.split('\t')[0] for l in open('w/UN/%s.pick.tsv'%k) for a in [l.split('\t')[0]]+l.split('\t')[1].split()}; bad=0; print('row\told test\tform tried\tlength, form\tcallees\treason')
for a,_,old,f,w,y in T:
    if y=='new': continue
    s=open(ut.one('src/compiled',a,''),encoding='latin1').read(); n=re.search(r'^// Leaf: (\S+)',s,re.M)[1]; o=Ob(FR+'/%s.obj'%U[a]); d,R=o.code(n)[:2]; c=[r[1][0] for r in R if not r[1][0].startswith(('??_7','??_C'))]; sh={re.match(r'\?\?[0-9A-Z_]+[A-Za-z]*(?=@)|\?\?[23]|\?\w+|.*',x)[0].split('@')[0] for x in c}
    why=w.replace('refused: ','') if w.startswith('refused') else ('another length' if len(d) not in LEN[f] else '')+(' other callees' if f in CAL and not any(sh==x for x in CAL[f]) else '')
    if not why.strip(): why='UNEXPLAINED'; bad=1
    print(a,old,f,'%d, %s'%(len(d),sorted(LEN.get(f,[]))),' '.join(x[:50] for x in c)[:260] or '-',why.strip(),sep='\t')
X=collections.defaultdict(list)
for a,_,old,f,w,y in T:
    if old=='copy' and y=='new':
        t=open(ut.one('tests',a,'_test'),encoding='latin1').read(); t=re.sub(r'//[^\n]*','',t); t=re.sub(r'0x[0-9A-Fa-f]{6,8}|[0-9a-f]{8}','ADR',t); cl=set(re.findall(r'\b(?:C[A-Z]\w+|[A-Z]\w*Script\w*)\b',t))-{'CScriptThing','CEntityScriptBase','CScriptBase','CLevelScriptBase','CScriptDataBase','CGameScriptInterfaceBase','CCountedPointer','CCPPointerInfo','CPersistContext'}
        for i,x in enumerate(sorted(cl,key=lambda x:t.index(x))): t=re.sub(r'\b%s\b'%re.escape(x),'K%d'%i,t)
        m=t[t.index('int Check') if 'int Check' in t else t.index('int main'):]; X[f,re.sub(r'\s+',' ',m)].append(a)
print('# old copy tests that are replaced, by the text of their checks: %d texts'%len(X))
for (f,t),L in sorted(X.items(),key=lambda x:-len(x[1])): print('#',f,len(L),'rows, first',L[0],sep='\t')
sys.exit(bad)
