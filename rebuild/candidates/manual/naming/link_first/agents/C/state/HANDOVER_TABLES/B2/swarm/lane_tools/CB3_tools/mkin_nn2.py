# mkin_nn2.py: inputs of C_NONAME_2 (13 rest rows + 27 CLevelScriptBase rows + 008cc370 00a76580) and C_NONAME_4 (8 rows with a switch in a shared header + 6 thin rows of 00aa5c80)
import os,shutil,glob
L=os.environ['L']; os.chdir(os.environ['W'])
def mk(K,src,extra=(),hdr=()):
    I=f'{L}/in/{K}'; shutil.rmtree(I,ignore_errors=True); os.makedirs(I+'/src')
    for f in src: shutil.copy(f,I+'/src/')
    if hdr: os.makedirs(I+'/hdr'); [shutil.copy(f'{L}/nv/ovl/rebuild/include/engine/{h}.h',I+'/hdr/') for h in hdr]
    R=sorted([os.path.basename(f)[:8] for f in src]+list(extra)); open(I+'/HAND.tsv','w').write('owner\told\tnew\ttarget\n'); open(I+'/rows.txt','w').write('\n'.join(R)+'\n'); open(I+'/MODEL.tsv','w').write('row\n'+'\n'.join(R)+'\n')
    for f in ('KIT.tsv','nh.tsv'): shutil.copy(L+'/in/C_STHINGDTOR_3/'+f,I)
    print(K,len(R))
n1=set(open(L+'/in/C_NONAME_1/rows.txt').read().split()); cb2='0098d490 00b8b630 00bd6b90 00bd6df0 00cdeb40 00cdec30'.split()
a=[f'{L}/nv/nn/d/{x}.cpp' for x in open(L+'/nv/nn/ok.rows').read().split() if x not in n1 and x not in cb2]
mk('C_NONAME_2',a+sorted(glob.glob(L+'/nv/nn/cl/*.cpp'))+[f'{L}/nv/nn/h2/{x}.cpp' for x in ('008cc370','00a76580')])
mk('C_NONAME_4',[f'{L}/nv/nn/h2/{x}.cpp' for x in open(L+'/nv/nn/h2.rows').read().split()],'00aa7030 00aa7070 00aa70b0 00aa7120 00aa7160 00aa7460'.split(),('C3DMeshFileXLoader','CEnginePrimitiveOcclusionGroupManager','CEngineSubPrimitiveBoundingBox'))
