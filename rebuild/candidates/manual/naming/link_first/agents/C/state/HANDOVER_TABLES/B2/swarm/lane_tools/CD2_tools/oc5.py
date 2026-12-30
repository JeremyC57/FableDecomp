# oc5.py: C_SCRIPTNAMES_1 v2, trial: the five constructor rows whose local vector has no destructor; own function against HEAD's object, the copies against Fable.exe
import os,sys,re,subprocess; a4=sys.argv[1:]; L=os.environ['L']; src=open(L+'/tools/prhome.py').read().split("R9,RB=ref(")[0]; sys.argv=['x','C_PREDBASE_1']; exec(src); os.chdir(os.environ['W'])
AD.update({'??1CEntityScriptBase@@UAE@XZ':0xf35b40,'??1?$vector@VCScriptThing@@V?$allocator@VCScriptThing@@@std@@@std@@QAE@XZ':0x8ac970,'??3@YAXPAX@Z':0xbfe9bc,'??1CV_BookCollectingScript@NScript@@UAE@XZ':0xe57aa0})
G={'00d73220':('00d732c0',),'00e5f240':('00e5fcb0',),'00e5f640':('00e5fce0',),'00e5f880':('00e5fd10',),'00e54310':('00e57a80','00e57aa0')}
def text(a):
    t=open('rebuild/src/compiled/'+ent[a]['Source'],encoding='latin-1',newline='').read()
    if a=='00e54310': return f'#include "{os.environ["W"]}/rebuild/src/compiled/{ent["00e57aa0"]["Source"]}"\n'
    x='    vector() : _Vector_base<_Tp, _Alloc>(_Alloc()) { }\n'; assert t.count(x)==1,a; return t.replace(x,x+'    ~vector();                                              // <CScriptThing> 0x008AC970\n')
if __name__=='__main__':
  for a in G:
    q=f'{L}/nv/{a}.v.cpp'; o=q[:-3]+'obj'; h=f'{L}/nv/{a}.vh.obj'; open(q,'w',encoding='latin-1').write(text(a)); f=(ent[a].get('CompilerFlags') or '').split()
    for s,d in((q,o),('rebuild/src/compiled/'+ent[a]['Source'],h)):
        os.path.exists(d) and os.remove(d); r=subprocess.run(['python3','-I',os.environ['LT']+'/c32x/fx/cc.py',s,d]+f,capture_output=True,text=True)
        if not os.path.exists(d): print(a,s,(r.stdout+r.stderr)[-500:])
    n,b=g(o),g(h); m=[k for k in b if k.startswith('??0C') and 'NScript@@QAE@' in k and ('Data' in k)][0]
    print(a,f,'own',m[:40],'EQUAL' if m in n and n[m][0]==b[m][0] and [x for _,x,_ in n[m][1]]==[x for _,x,_ in b[m][1]] else ('DIFF',len(b[m][0]),m in n and len(n[m][0]),m in n and [(x,y) for (_,x,_),(_,y,_) in zip(b[m][1],n[m][1]) if x!=y]))
    for k in n:
        if k.startswith(('??_G','??1')): print('    ',k[:90],len(n[k][0]),[exe(n[k],int(x,16))[:200] for x in G[a] if (k.startswith('??_G') and x in('00d732c0','00e5fcb0','00e5fce0','00e5fd10','00e57a80') and k.split('@')[0][4:] in m) or (x=='00e57aa0' and k.startswith('??1CV_'))])
    print('     new',[k[:70] for k in n if k not in b],'gone',[k[:70] for k in b if k not in n])
