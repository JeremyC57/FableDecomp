# newhdr.py KIT : rows of the kit that still define a class locally which a header of r/KIT/inc/engine defines (gate step 1e: gains SHARED_HEADER_AVAILABLE when the header is new)
import sys,os,re,glob,subprocess
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/'+sys.argv[1]+'/'; G='/tmp/claude-0/s/912842151751/scratchpad/wt_cb2_g'
hd={os.path.basename(h)[:-2] for h in glob.glob(L+'inc/engine/*.h')}
old={os.path.basename(x)[:-2] for x in subprocess.run(['git','-C',G,'ls-files','rebuild/include/engine'],capture_output=True,text=True).stdout.split()}
n=0
for a in open(L+'in.txt').read().split():
    p=L+'e/%s.cpp'%a
    if not os.path.exists(p): continue
    t=re.sub(r'//[^\n]*','',open(p,encoding='latin-1').read())
    for c in set(re.findall(r'\b(?:class|struct)\s+(\w+)\s*(?::[^;{]*)?\{',t)):
        if c in hd: n+=1; print(a,c,'' if c in old else 'NEW HEADER: stops the gate')
print('NEWHDR',sys.argv[1],n)
