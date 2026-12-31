"""patchtext.py KIT rows|packed : is what the build packs the text that lies in the kit's folder? (main, 29 Dec 2026; C_NCURE_18: two tests changed after rehd.sh, two new tests had no patch)
rows   : the patches r/KIT/patches/ROW.patch and ROW.test.patch, applied on the head, give e/ROW.cpp and et/ROW.cpp byte for byte.
packed : the same for r/KIT/b.patch. rkfix.py writes comments of the row sources anew, so there a source must be equal without its comments; a test byte for byte.
Every difference and every text without a patch is a line PATCHTEXT STOP with the address. Exit 1 if there is one. Writes only a temporary directory of its own."""
import sys,os,re,glob,subprocess,tempfile
S='/tmp/claude-0/s/912842151751/scratchpad'; K,M=sys.argv[1:3]; assert M in('rows','packed'); R=os.environ.get('PT_DIR') or f'{S}/lanes/CB2/r/{K}'; G=S+'/wt_cb2_g'; REF='origin/FullDecomp-C'
rows=open(R+'/in.txt').read().split(); bad=[]; n=0
def git(*a): return subprocess.run(['git','-C',G,*a],capture_output=True)
want=[]
# 2026-12-31, C_ONE_13: a row of out.txt AND hand/HANDOWN.in is not in b.patch; handown.py stages hand/src/ROW.cpp for it. packed: that text is read in place of the patched one, byte for byte. Only its source; a test of such a row still needs a patch
L1=lambda f:{l.split()[0] for l in open(R+'/'+f) if l.strip() and l[0]!='#'} if os.path.exists(R+'/'+f) else set()
HAND=L1('out.txt')&L1('hand/HANDOWN.in') if M=='packed' else set(); byhand=0
for d,sub,end,pe in (('e','src/compiled','_%s.cpp','.patch'),('et','tests','_%s_test.cpp','.test.patch')):
    for a in rows:
        p=f'{R}/{d}/{a}.cpp'
        if not os.path.exists(p): continue
        f=[x for x in git('ls-tree','--name-only',REF,f'rebuild/{sub}/{a[:2]}/{a[2:4]}/').stdout.decode().split() if x.endswith(end%a)]
        if len(f)!=1: bad.append((a,d,'%d files of this row at the head'%len(f))); continue
        want.append((a,d,f[0],open(p,'rb').read(),pe))
def strip(b):   # comments out, strings kept, blank space made even
    t=b.decode('latin-1'); t=re.sub(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|//[^\n]*|/\*.*?\*/',lambda m:m[0] if m[0][0] in '"\'' else ' ',t,flags=re.S); return t.split()
with tempfile.TemporaryDirectory(dir=S+'/cb1tmp') as t:
    env=dict(os.environ,GIT_CEILING_DIRECTORIES=os.path.dirname(t))
    def put(f,b): os.makedirs(os.path.dirname(t+'/'+f),exist_ok=True); open(t+'/'+f,'wb').write(b)
    base={}
    if M=='packed':
        P=open(R+'/b.patch','rb').read().decode('latin-1'); fs=re.findall(r'(?m)^--- a/(\S+)',P)
        for f in set(fs)|{w[2] for w in want}: base[f]=git('show',REF+':'+f).stdout; put(f,base[f])
        r=subprocess.run(['git','apply','-p1',R+'/b.patch'],cwd=t,capture_output=True,text=True,env=env)
        if r.returncode: print('PATCHTEXT STOP b.patch does not apply:',r.stderr[:300]); sys.exit(1)
    for a,d,f,x,pe in want:
        n+=1
        if M=='rows':
            b=git('show',REF+':'+f).stdout; put(f,b); q=f'{R}/patches/{a}{pe}'; has=os.path.exists(q) and os.path.getsize(q)>0
            if has:
                r=subprocess.run(['git','apply','-p1',q],cwd=t,capture_output=True,text=True,env=env)
                if r.returncode: bad.append((a,d,'its patch does not apply: '+r.stderr.strip()[:120])); continue
        else: has=f in fs
        y=open(t+'/'+f,'rb').read()
        if d=='e' and a in HAND:
            h=f'{R}/hand/src/{a}.cpp'; byhand+=1
            if has: bad.append((a,d,'staged by hand and in b.patch too'))
            elif not os.path.exists(h) or open(h,'rb').read()!=x: bad.append((a,d,'hand/src has another text'))
            continue
        if not has:
            if y!=x: bad.append((a,d,'the text has no patch'))
        elif y!=x and not (M=='packed' and d=='e' and strip(y)==strip(x)):
            i=next((i for i,(u,v) in enumerate(zip(y.split(b'\n'),x.split(b'\n'))) if u!=v),-1)+1; bad.append((a,d,'text and patch differ, first line %d'%i))
for a,d,w in bad: print('PATCHTEXT STOP',a,{'e':'source','et':'test'}[d],w)
print('PATCHTEXT %s %s texts %d differ %d'%(K,M,n,len(bad))+(' by hand %d'%byhand if byhand else '')); sys.exit(1 if bad or not n else 0)
