import subprocess,os
K='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_ONEFILE_3/'; W='/tmp/claude-0/s/912842151751/scratchpad/wt_coord/'
G={'00ab':('vtx','00ab37b0'),'00ad':('sph','00add690'),'00b3':('res','00b3be10'),'00be':('mesh','00be2cd0'),'00f3':('frac','00f35c60')}
fl=subprocess.run(['git','-C',W,'ls-files','rebuild/src/compiled'],capture_output=True,text=True).stdout.split('\n')
P=lambda a:[x for x in fl if x.endswith('_%s.cpp'%a)][0]
HD={}
if os.path.exists(K+'heads.py'): exec(open(K+'heads.py').read())
for a in open(K+'in.txt').read().split():
    g,h=G[a[:4]]; t=open(W+P(a),encoding='latin-1').read()
    head=HD.get(a) or ''.join(l+'\n' for l in t.split('\n')[:40] if l.startswith('//'))
    open(K+'e/%s.cpp'%a,'w',encoding='latin-1').write(head+(open(K+'units/%s.cpp'%g).read() if a==h else '#include "../src/compiled/%s"\n'%P(h).split('src/compiled/')[1]))
