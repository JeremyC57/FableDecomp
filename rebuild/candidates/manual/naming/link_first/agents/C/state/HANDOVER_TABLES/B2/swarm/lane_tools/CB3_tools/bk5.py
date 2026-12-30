# bk5.py: trial of 0x00E54310 on the shared header CV_BookCollectingScript.h (C_SCRIPTNAMES_1's text) with the constructor declared
import os,sys,subprocess; L=os.environ['L']; s=open(L+'/tools/oc5.py').read(); exec(s.split("if __name__")[0]); K=os.environ['KITS']+'/C_SCRIPTNAMES_1/stage/rebuild/'
h=open(K+'include/engine/CV_BookCollectingScript.h',encoding='latin-1').read(); d=L+'/nv/bk/engine'; os.makedirs(d,exist_ok=True)
k='#endif\npublic:\n#ifdef FABLE_RETAIL_CV_BOOKCOLLECTINGSCRIPT_VIRTUALS'; assert h.count(k)==1
h=h.replace(k,'#endif\npublic:\n#ifdef FABLE_RETAIL_CV_BOOKCOLLECTINGSCRIPT_CTOR\n    CV_BookCollectingScript(CScriptDataBase* data, CGameScriptInterfaceBase& game);   // 0x00E54310\n#endif\n#ifdef FABLE_RETAIL_CV_BOOKCOLLECTINGSCRIPT_VIRTUALS'); open(d+'/CV_BookCollectingScript.h','w',encoding='latin-1').write(h)
a='00e57a80'; t=open([os.path.join(r,f) for r,_,F in os.walk(K+'src') for f in F if f.endswith(a+'.cpp')][0],encoding='latin-1').read()
i,j=t.index('#define FABLE_RETAIL_NSCRIPT'),t.index('namespace {'); u=t[i:j].replace('_EMIT_VFTABLE','_CTOR').replace('#include "engine/CV_BookCollectingScript.h"',f'#include "{d}/CV_BookCollectingScript.h"')+'''namespace NScript {
CV_BookCollectingScript::CV_BookCollectingScript(CScriptDataBase* data, CGameScriptInterfaceBase& game)
    : CLevelScriptBase<CQ_SunnyvaleMasterData>(data, game)
{
}
}
'''
q=L+'/nv/bk.cpp'; open(q,'w',encoding='latin-1').write(u); o=L+'/nv/bk.obj'; hh=L+'/nv/bkh.obj'; f=(ent['00e54310'].get('CompilerFlags') or '').split()
for s,x in((q,o),('rebuild/src/compiled/'+ent['00e54310']['Source'],hh)):
    os.path.exists(x) and os.remove(x); r=subprocess.run(['python3','-I',os.environ['LT']+'/c32x/fx/cc.py',s,x]+f,capture_output=True,text=True)
    if not os.path.exists(x): print((r.stdout+r.stderr)[-900:]); sys.exit()
n,b=g(o),g(hh); m='??0CV_BookCollectingScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z'
print([k for k in b if k.startswith('??0CV_')],[k for k in n if k.startswith('??0CV_')]); m=[k for k in b if k.startswith('??0CV_')][0]
if m in n: print('own','EQUAL' if n[m][0]==b[m][0] else ('DIFF',len(b[m][0]),len(n[m][0])),'names',[(x,y) for (_,x,_),(_,y,_) in zip(b[m][1],n[m][1]) if x!=y])
for k in n:
    if k.startswith(('??_G','??1')): print('  ',k[:80],len(n[k][0]),(exe(n[k],0xe57a80) if k.startswith('??_GCV') else exe(n[k],0xe57aa0)[:500] if k.startswith('??1CV') else ''))
