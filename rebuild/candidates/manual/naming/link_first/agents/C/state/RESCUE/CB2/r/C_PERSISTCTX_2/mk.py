K='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_PERSISTCTX_2/'; import subprocess,os
W='/tmp/claude-0/s/912842151751/scratchpad/wt_coord/'
T=open(K+'unit.cpp').read(); fl=subprocess.run(['git','-C',W,'ls-files','rebuild/src/compiled'],capture_output=True,text=True).stdout.split('\n'); H='009badd0'
if os.path.exists(K+'heads.py'): exec(open(K+'heads.py').read())
hp=[x for x in fl if x.endswith('_%s.cpp'%H)][0].split('compiled/')[1]
for a in open(K+'in.txt').read().split():
    p=[x for x in fl if x.endswith('_%s.cpp'%a)][0]; t=open(W+p,encoding='latin-1').read()
    head=globals().get('HD',{}).get(a) or ''.join(l+'\n' for l in t.split('\n')[:40] if l.startswith('//'))
    open(K+'e/%s.cpp'%a,'w',encoding='latin-1').write(head+(T if a==H else '#include "../src/compiled/%s"\n'%hp))
