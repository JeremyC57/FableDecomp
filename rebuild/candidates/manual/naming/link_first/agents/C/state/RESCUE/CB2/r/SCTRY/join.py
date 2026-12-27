import subprocess,re,os
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; K=L+'r/C_STATICS_2/'; X=L+'extra/C_STATICS_2/'; G=S+'wt_cb2_g'
git=lambda *a:subprocess.run(['git','-C',G,*a],capture_output=True,text=True,check=True).stdout
files=git('ls-files','rebuild/src/compiled').split(); src=lambda a:[f for f in files if f.endswith('_%s.cpp'%a)][0]
T='std::_Rb_tree<signed char, signed char, std::_Identity<signed char>, std::less<signed char>, std::allocator<signed char>>'; ST='std::set<signed char, std::less<signed char>, std::allocator<signed char>>'
IT='std::_Rb_tree_iterator<signed char, std::_Nonconst_traits<signed char>>'
t='?$_Rb_tree@CCU?$_Identity@C@std@@U?$less@C@2@V?$allocator@C@2@@std@@'; ER='?_M_erase@'+t+'AAEXPAU?$_Rb_tree_node@C@2@@Z'
sc=lambda s:s.replace('?$_Rb_tree@DDU?$_Identity@D@std@@U?$less@D@2@V?$allocator@D@2@@std@@','?$_Rb_tree@CCU?$_Identity@C@std@@U?$less@C@2@V?$allocator@C@2@@std@@').replace('?$_Rb_tree_iterator@DU?$_Nonconst_traits@D@std@@@','?$_Rb_tree_iterator@CU?$_Nonconst_traits@C@std@@@').replace('ABD0@Z','ABC0@Z').replace('ABD@Z','ABC@Z')
self_={}
for l in git('show','HEAD:rebuild/oracles/self_symbols.tsv').splitlines():
    p=l.split('\t'); self_[p[0]]=p[1] if len(p)>1 else ''
B=[l.split('\t') for l in git('show','HEAD:rebuild/oracles/reloc_bindings.tsv').splitlines()]
NEW={'00510da0':(ER,T,'_M_erase'),'00512aa0':('?clear@'+t+'QAEXXZ',T,'clear'),'00514620':('??1'+t+'QAE@XZ',T,'~_Rb_tree'),'005159e0':('??1?$set@CU?$less@C@std@@V?$allocator@C@2@@std@@QAE@XZ',ST,'~set'),
 '0050df80':(None,IT,'operator--'),'00513880':(None,T,'_M_insert'),'00514b50':(None,T,'insert_unique')}
rows=['004fe7f0','0050df80','00510da0','00512aa0','00513880','00514620','00514b50','005159e0']
fam={'00510da0','0050df80','00513880','00514b50'}; H=[]
def leaf(a): return re.search(r'(?m)^// Leaf: (\S+)',git('show','HEAD:'+src(a))).group(1)
for a in rows:
    if a!='004fe7f0':
        old=self_.get(a) or leaf(a); n=NEW[a][0] or sc(old); assert n!=old,a; H.append((a,old,n,a))
    for q in B:
        if len(q)>2 and q[2]==a and q[1] in fam and q[1]!=a:
            n=ER if q[1]=='00510da0' else sc(q[0]); assert n!=q[0],q; H.append((a,q[0],n,q[1]))
h=open(K+'HAND0.tsv').read().rstrip('\n').split('\n'); assert not any(l[:8] in rows for l in h)
open(K+'HAND0.tsv','w').write('\n'.join(h+['\t'.join(q) for q in H])+'\n')
# texts: B's draft for four rows, the forms of the proven set<char> rows for the other four
P=open(L+'r/SCTRY/B.patch').read(); D=S+'tmp_sc'; subprocess.run(['rm','-rf',D]); os.makedirs(D)
for a in ('004fe7f0','0050df80','00513880','00514b50'):
    f=src(a); os.makedirs(D+'/'+os.path.dirname(f),exist_ok=True); open(D+'/'+f,'w').write(git('show','HEAD:'+f))
    d=[x for x in re.split(r'(?m)^(?=diff --git)',P) if x.startswith('diff --git a/'+f+' ')][0]; r=subprocess.run(['patch','-p1','--no-backup-if-mismatch'],input=d,cwd=D,capture_output=True,text=True); assert r.returncode==0 and 'FAILED' not in r.stdout,r.stdout+r.stderr; print(a,r.stdout.strip()[-60:])
    x=open(D+'/'+f).read()
    if a!='004fe7f0': x=x.replace(' (agentFAM12)','').replace('(agentFAM12 CALLEE_FIXES.tsv; ','(').replace('(agentFAM12 CALLEE_FIXES.tsv;','(')
    open(K+'e/%s.cpp'%a,'w').write(x)
subprocess.run(['rm','-rf',D])
TI='std::_Rb_tree<signed char, signed char, std::_Identity<signed char>, std::less<signed char>, std::allocator<signed char> >'
NM='// Name: STLport 4.6; the set is the local variable of CWorldMap::GetSoundThemesUsedInCurrentRegion 0x004FE7F0. FableWin.pdb and Ego_d.pdb list ?GetSoundTheme@CGameMapCell@@QBECXZ (a signed char) and std::set<signed char>.\n'
MD='// Model: the shared stlport/fable_map.h; the explicit instantiation makes the compiler write this one member.\n#define FABLE_RETAIL_STLP_MAP\n#include "stlport/fable_map.h"\n\n'
def hd(a,what,n): return '// std::set<signed char>: %s\n// Leaf: %s\n// Retail: Fable.exe (TLC, VC7.1) function @ 0x%s, %d bytes.\n'%(what,NEW[a][0],a.upper(),n)+NM
w=lambda a,x:open(K+'e/%s.cpp'%a,'w').write(x)
w('00510da0',hd('00510da0','_M_erase(_Rb_tree_node<signed char>* x) -- frees a subtree without rebalancing',51)+MD+'template void %s::_M_erase(std::_Rb_tree_node<signed char>* x);\n'%TI)
w('00512aa0',hd('00512aa0','clear() -- frees all nodes and resets the header',51)+MD+'template void %s::clear();\n'%TI)
w('00514620',hd('00514620','the destructor of the tree -- frees all nodes and the header',66)+'// Tree or set: 0x005159E0 has the same bytes. 0x005145E0, directly in front of this function, returns with `ret 8`: the constructor _Rb_tree(const less&, const allocator&).\n'+MD+'template %s::~_Rb_tree();\n'%TI)
w('005159e0',hd('005159e0','the destructor of the set -- frees all nodes and the header',66)+'// Tree or set: 0x00514620 has the same bytes. 0x005159A0, directly in front of this function, returns with a plain `ret`: the constructor set().\n'+MD.replace('the explicit instantiation makes the compiler write this one member.','the function is written out of line because its address is taken.')+
'''namespace {   // Fidelity: scaffolding, not retail (makes the compiler write the inline destructor out of line; never called)
void DestroySet(std::set<signed char>* s) { s->~set(); }
void (*ReferenceDestroySet())(std::set<signed char>*) { return &DestroySet; }
}
''')
# tables
M={}
for l in open(G+'/rebuild/manifest/functions.tsv',encoding='utf-8'):
    p=l.split('\t'); M[p[0]]=(p[1],p[2])
O={}
for l in open(G+'/rebuild/oracles/auto-re-candidates.tsv',encoding='utf-8'):
    p=l.rstrip('\n').split('\t')
    if p[0] in NEW: O[p[0]]=p
print({a:O.get(a,['-'])[:4] for a in NEW})
ps=open(G+'/rebuild/build_candidates.ps1',encoding='utf-8-sig').read()
def app(f,ls):
    t=open(X+f).read(); t=t if t.endswith('\n') else t+'\n'; open(X+f,'w').write(t+''.join('\t'.join(l)+'\n' for l in ls))
cat=[];lab=[];man=[];ora=[]
for a,(s,m,n) in sorted(NEW.items()):
    b=ps[ps.index("Address = '%s'"%a):]; om=re.search(r"Module = '([^']*)'",b)[1]
    cat.append((a,'Module',om,m)); lab.append((a,m+'::'+n,'STLport function of the local set<signed char> of 0x004FE7F0')); man.append((a,m,n,*M[a])); ora.append((a,'name',O[a][1] if a in O else om+'::'+M[a][0],m+'::'+n))
app('CATALOG_EDITS.tsv',cat); app('LABELS.tsv',lab); app('MANIFEST_RELABEL.tsv',man); app('ORACLE_EDITS.tsv',ora)
q='?clear_00512aa0@@YIXPAVCTCCarryable@@@Z'; app('DESCRIPTIVE.tsv',[('delete','00512aa0',q,'','was:%s C_STATICS_2: now %s (STLport function; the element type is the one of CGameMapCell::GetSoundTheme, FableWin.pdb and Ego_d.pdb)'%(q,NEW['00512aa0'][0]))])
for f in (K+'in.txt',K+'all.txt',L+'claims/C_STATICS_2.txt'):
    z=sorted(set(open(f).read().split())|set(rows)); open(f,'w').write(('\n' if f!=K+'in.txt' or '\n' in open(f).read().strip() else ' ').join(z)+'\n'); print(f[-25:],len(z))
for q in H: print(*[x[:110] for x in q])
