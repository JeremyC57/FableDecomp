import os,io,contextlib
with contextlib.redirect_stdout(io.StringIO()): exec(open(os.environ['L']+'/v12/pk/reach4.py').read())
BAD={'libpk/CAudioFormat.h','libpk/CSoundAtmos.h','libpk/CStreamSoundBank.h','libpk/PKCTRKeyedList.h'}
drop={r for r in X if X[r]&BAD}
# whole address groups leave
import subprocess,sys
sys.argv=['x']
ns={}
with contextlib.redirect_stdout(io.StringIO()): exec(open(L+'/v12/pk/cut3.py').read(),ns)
K1=ns['K'][0]; keep=[g for g in K1 if not g[0]&drop]; gone=[g for g in K1 if g[0]&drop]
ks=set().union(*[g[0] for g in keep]); print('rows without them',len(ks),'tables',len(set().union(*[g[2] for g in keep])),'| later rows',sum(len(g[0]) for g in gone),'tables',len(set().union(*[g[2] for g in gone])))
hs=set().union(*[X[r] for r in ks if r in X])&H; old=[h for h in hs if os.path.exists(W+'/rebuild/include/'+h)]
print('headers',len(hs),'edited',len(old),'new',len(hs)-len(old))
open(L+'/v12/pk/pk1a.lst','w').write('\n'.join(sorted(ks))+'\n'); open(L+'/v12/pk/pk1a.hd','w').write('\n'.join(sorted(hs))+'\n')
P1={re.search(r' b/(\S+)',x.split('\n')[0])[1]:x for x in re.split(r'(?m)^(?=diff --git )',P) if x.startswith('diff')}
for h in sorted(old):
    x=P1['rebuild/include/'+h]; m=[l for l in x.split('\n') if l.startswith('-') and not l.startswith('---')]; g=subprocess.run(['git','-C',W,'grep','-l',h,'HEAD','--','rebuild/src/compiled','rebuild/include'],capture_output=True,text=True).stdout.split()
    print('%-34s removed lines %3d, named in %3d files, of them kit rows %d'%(h,len(m),len(g),len([a for a in g if a[-12:-4] in ks])))
