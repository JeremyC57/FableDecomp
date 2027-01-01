"""v4e0.py : forms of the scaffolding of 0053e4e0, own function + every addressed copy + the list<long> deleting destructor"""
import sys,os; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']+'/used'); from scan import *; from lib7 import *
K=os.environ['L']+'/kit_C_STRONG_1'; s=open(W+'rebuild/src/compiled/00/53/NUISystemCMenuEntry_CMenuEntry_0053e4e0.cpp').read()
D='template <> inline _List_base<long, allocator<long> >::~_List_base()\n{\n    clear();\n    _M_node.deallocate(_M_node._M_data, 1);\n}\n'; assert D in s
LD='template <> inline list<long, allocator<long> >::~list() {}\n'
off='}\n#pragma optimize("", on)\nnamespace NUISystem {'; assert off in s
FL=LD.replace('inline','FABLE_FORCEINLINE'); A2='}\n#pragma optimize("", on)\nnamespace std {\n'; B2='}\nnamespace NUISystem {'
DF='#pragma optimize("s", on)\nnamespace std {\n'
end=s.rstrip()+'\n'
# order: the specializations behind the destructor (declared in front, defined behind)
decl='template <> _List_base<long, allocator<long> >::~_List_base();\n'
H='namespace {\ntypedef std::list<long> TSelf;\nvoid EmitDeletingDestructor(TSelf* p)\n{\n    p->~TSelf();\n}\n}\n'
NS='namespace NUISystem {\nCMenuEntry::~CMenuEntry()'; assert NS in s
def pre(a,b): return s.replace(NS,a+H+b+NS)
def post(a,b=''): return end+a+H+b
V={'pre_d0':pre('#pragma inline_depth(0)\n','#pragma inline_depth()\n'),'pre_s':pre('#pragma optimize("s", on)\n','#pragma optimize("", on)\n'),
 'pre_s_d1':pre('#pragma optimize("s", on)\n#pragma inline_depth(1)\n','#pragma inline_depth()\n#pragma optimize("", on)\n'),
 'post_d0':post('#pragma inline_depth(0)\n','#pragma inline_depth()\n'),
 'ldtor_ai_off':s.replace(D,'#pragma auto_inline(off)\n'+D+'#pragma auto_inline(on)\n'),
 'dtor_s_list_s_rec':s.replace(D,D+'#pragma inline_recursion(on)\n').rstrip()+'\n',
 'virt':s.replace('#pragma optimize("s", on)\nnamespace std {','namespace std {',1).replace(D,'#pragma optimize("s", on)\n'+D+'#pragma optimize("", on)\n'),
 'dtor_y':s.replace('#pragma optimize("s", on)','#pragma optimize("sy", on)'),
 'dtor_plain_body':s.replace(D,D.replace('inline ','')) }
d=K+'/v4e0'; os.makedirs(d,exist_ok=True); env=dict(os.environ,FABLE_ROOT=W[:-1],FABLE_REPO=W[:-1],C32X_TOOLSET='')
G='??_G?$list@JV?$allocator@J@std@@@std@@QAEPAXI@Z'; T.setdefault(G,[]); T['??1?$list@JV?$allocator@J@std@@@std@@QAE@XZ']=[]
for n,t in V.items():
    p=d+'/%s.cpp'%n; open(p,'w').write(t)
    r=subprocess.run(['nice','-n','10','python3','-I','-B',W+'tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',p,p[:-4]+'.obj'],cwd=W,capture_output=True,text=True,env=env)
    if r.returncode: print(n,'COMPILE',r.stdout[-300:]); continue
    o=Ob(p[:-4]+'.obj'); c=o.code(G) if G in o.fn else None
    print(n,'own',compare(o,'??1CMenuEntry@NUISystem@@UAE@XZ','0053e4e0'),'| G calls',c and c[1][0][1][0][:30],'| not equal',[(f[:40],h) for f in o.fn for h in T.get(f,()) if compare(o,f,h)[0]!='equal'],flush=True)
