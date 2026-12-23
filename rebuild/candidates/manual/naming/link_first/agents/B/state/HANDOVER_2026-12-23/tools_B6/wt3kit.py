"""wt3kit.py on|off kNN : put a kit's headers (hdr/N.patch), thin sources and tests into wt3 for a trial compile of thin include rows, or take them out again (the files as they were stand in kNN/wt3save)"""
import sys,os,glob,shutil,re
P='LANEROOT/p9_b6/'; m,k=sys.argv[1:3]; W=P+'wt3/'; SV=P+k+'/wt3save/'
if m=='on':
    assert not os.path.exists(SV); L=[]
    for f in glob.glob(P+k+'/hdr/*.patch'): L+=re.findall(r'^\+\+\+ b/(\S+)',open(f).read(),re.M)
    T=[(f,glob.glob(W+f'rebuild/src/compiled/0?/*/*_{os.path.basename(f)[:8]}.cpp')) for f in glob.glob(P+k+'/thin/*.cpp')]
    T+=[(f,glob.glob(W+f'rebuild/tests/0?/*/*_{os.path.basename(f)[:8]}_test.cpp')) for f in glob.glob(P+k+'/tests/*.cpp')]
    for f,p in T: assert len(p)==1,(f,p)
    for x in L+[p[0][len(W):] for f,p in T]:
        os.makedirs(os.path.dirname(SV+x),exist_ok=True); shutil.copy2(W+x,SV+x) if os.path.exists(W+x) else open(SV+'NEW','a').write(x+'\n')
    assert not L or os.system(f'python3 {P}{k}/hdr.py {W}')==0
    for f,p in T: shutil.copyfile(f,p[0])
    print('on',len(L),'headers',len(T),'files')
else:
    n=0
    if os.path.exists(SV+'NEW'):
        for x in open(SV+'NEW').read().split(): os.remove(W+x)
        os.remove(SV+'NEW')
    for d,_,fs in os.walk(SV):
        for f in fs: x=os.path.relpath(d+'/'+f,SV); shutil.copy2(d+'/'+f,W+x); n+=1
    os.rename(SV[:-1],P+k+'/wt3save.done'); print('off',n,'files')
