import sys,os,glob,shutil,subprocess; S=os.environ['S']; sys.path.insert(0,S+'/keep/ED6'); import fcmp
src,=glob.glob('w/f7c/rebuild/src/compiled/00/46/*00461f7c.cpp'); t=open(src).read().rstrip('\n')+'\n'; own='??4CHeroCombatDef@@QAEAAV0@ABV0@@Z'
E=['as is','#pragma optimize("y", on)','#pragma optimize("y", off)','#pragma optimize("s", off)','#pragma optimize("", on)','#pragma optimize("t", on)','#pragma optimize("", on)\n#pragma optimize("s", on)']; O={}
for i,e in enumerate(E):
    d='w/fend%d'%i; shutil.rmtree(d,ignore_errors=True); os.makedirs(d+src[5:][:src[5:].rfind('/')]); shutil.copytree('w/f7c/rebuild/include',d+'/rebuild/include')
    open(d+src[5:],'w').write(t+('' if e=='as is' else e+'\n')); r=subprocess.run(['python3','-B','sample.py','/tmp/rf',d,d+'/on'],capture_output=True,text=True); p=d+'/on/obj/00461f7c.obj'; O[e]=fcmp.f(p) if os.path.exists(p) else print(e,'NO OBJECT',r.stdout[-300:])
B=O['as is']
for e in E:
    v=O[e]; print('==',e.replace('\n',' + '),'| own',v[own][1],'equal' if v[own][1:]==B[own][1:] else 'CHANGED')
    for k in sorted(v):
        if k!=own and (e=='as is' or k not in B or v[k][1:]!=B[k][1:]) : print('    ',k[:110],B.get(k,(0,0))[1],'->',v[k][1], v[k][2].hex() if v[k][1]<24 and isinstance(v[k][2],bytes) else '')
