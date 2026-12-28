# lk20.py : the 20 objects of the one text in one link, as they are (must fail) and with the two rules of link_first/gen (gen_cut.py: a name with a home row keeps only that row's definition; gen_vars.py: one storage, and a start-up pointer only in the object of its row)
import os,sys,re,struct
from pathlib import Path
S=os.environ['S']; W=S+'/wt_cb2_h'; os.chdir(W); sys.path[:0]=[W+'/tools/decomp_pipeline',S+'/wt_coord/tools/decomp_pipeline/linux_lane/lane_tools/link_first/gen']; sys.dont_write_bytecode=True
a_=sys.argv; sys.argv=['x']; import verify_and_land as V, coffedit, lkcommon as K, subprocess; sys.argv=a_
R=Path(S+'/lanes/CB2/r/C_ONEFILE_2'); w=R/'lk'; w.mkdir(exist_ok=True); e=V.env(); rows=(R/'in.txt').read_text().split(); N='?NullString@CWideString@@2V1@A'
home={re.search(r'^// Leaf: (\S+)',(R/'e'/(a+'.cpp')).read_text(),re.M)[1]:a for a in rows}
T=(R/'et/01223da0.cpp').read_text(); i=T.index('int main()'); own=re.search(r'#include "\.\./src/compiled/\S+"\n',T); T=T[:i]+'''extern "C" void* __fastcall First(void*);
#pragma comment(linker, "/alternatename:@First@4=??0CWideString@@QAE@XZ")
int main()
{
    void* s; First(&s);
    std::printf("start-up functions registered %d, strings %ld, text of NullString %s\\n", g_ends, g_strings - 1, g_null.PStringData ? "some" : "none");
    return g_ends != 1 || g_strings != 2 || g_null.PStringData != 0;
}
'''
(w/'m.cpp').write_text(T.replace(own.group(0),'') if own else T); V.run_tool(V.VC/'bin'/'cl.exe',['/nologo','/c','/Od','/W3','/I'+W+'/rebuild/include',f'/Fo{w}/m.obj',str(w/'m.cpp')],V.toolset_env(e))
def link(objs,exe):
    p=w/exe; p.unlink(missing_ok=True); m=w/exe.replace('.exe','.map'); m.unlink(missing_ok=True)
    l=V.run_tool(V.VC/'bin'/'link.exe',['/nologo',f'/out:{p}','/map','/opt:noref']+[str(o) for o in objs]+[str(w/'m.obj')],V.toolset_env(e))
    er=l.stdout+l.stderr; print(exe,'LNK2005',len(re.findall('LNK2005',er)),'other errors',sorted(set(re.findall(r'LNK\d+',er))-{'LNK2005'}),'made' if p.exists() else 'not made'); return p,m,er
raw=[]; cut=[]; ptr=0; gone=0
for a in rows:
    b=(R/'e'/(a+'.obj')).read_bytes(); raw.append(R/'e'/(a+'.obj')); ob=K.Obj(b)
    nul=set() if a=='01223da0' else {(k,ra) for k in range(1,len(ob.secs)+1) if ob.secs[k-1][0].startswith(b'.CRT$XC') for ra,si,_ in ob.relocs(k)}; ptr+=len(nul)
    aw={} if a=='01223da0' else {(s[0],s[1],s[2]):N for s in ob.syms.values() if s[0]==N and s[1]>0}
    b=coffedit.edit(b,away=aw,nulls=nul); names={n for n,h in home.items() if h!=a and not n.startswith('_$E')}&{s[0] for s in K.Obj(b).syms.values() if s[1]>0}; gone+=len(names)
    o=w/(a+'.obj'); o.write_bytes(coffedit.cut(b,names)); cut.append(o)
print('objects',len(rows),'pointers cut',ptr,'definitions cut',gone)
p,m,er=link(raw,'raw.exe'); print(' first:',next((x for x in er.split('\n') if 'LNK2005' in x),'')[-160:].strip())
p,m,er=link(cut,'cut.exe'); 
if not p.exists(): print(er[:1500]); sys.exit(1)
t=m.read_text(errors='replace')
for n in sorted(home): 
    c=[l.split() for l in t.split('\n') if ' '+n+' ' in l]; 
    if not n.startswith('_$E') and (len(c)!=1 or not any(home[n] in x.lower() for x in c[0])): print(' map',n,c)
print('names in the map once, from the object of their row:',sum(1 for n,h in home.items() if not n.startswith('_$E') and sum(1 for l in t.split('\n') if ' '+n+' ' in l and h+'.obj' in l.lower())==1),'of',len(home)-2)
r=subprocess.run([V.WINE,str(p)],capture_output=True,text=True,env=e,timeout=20); print('run rc',r.returncode,r.stdout.strip())
# control: every start-up pointer stays
c2=[]
for a in rows:
    b=(R/'e'/(a+'.obj')).read_bytes(); ob=K.Obj(b); aw={} if a=='01223da0' else {(s[0],s[1],s[2]):N for s in ob.syms.values() if s[0]==N and s[1]>0}; b=coffedit.edit(b,away=aw)
    names={n for n,h in home.items() if h!=a and not n.startswith('_$E')}&{s[0] for s in K.Obj(b).syms.values() if s[1]>0}; o=w/(a+'.c.obj'); o.write_bytes(coffedit.cut(b,names)); c2.append(o)
p,m,er=link(c2,'ctl.exe'); r=subprocess.run([V.WINE,str(p)],capture_output=True,text=True,env=e,timeout=20) if p.exists() else None; print('control rc',r and r.returncode,r and r.stdout.strip())
