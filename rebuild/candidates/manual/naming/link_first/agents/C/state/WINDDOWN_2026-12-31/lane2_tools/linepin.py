"""linepin.py KIT (cwd-free): names1/linenum.py's rule on r/KIT/inc against HEAD: a line with FABLE_STATIC_ASSERT( or __LINE__ keeps its number and text; FABLE_STATIC_ASSERT_AT(N, ..) counts as line N."""
import re,os,sys,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad/'; I=S+'lanes/CB2/r/%s/inc/'%sys.argv[1]; A=re.compile(r'FABLE_STATIC_ASSERT_AT\((\d+),\s*'); P=re.compile(r'FABLE_STATIC_ASSERT\(|__LINE__'); n=bad=0
def rd(t):
    r=[]
    for i,l in enumerate(t.split('\n'),1):
        l=l.strip()
        if l.startswith(('//','#define','# define')): continue
        m=A.search(l)
        if m: r.append((int(m[1]),A.sub('FABLE_STATIC_ASSERT(',l)))
        elif P.search(l): r.append((i,l))
    return r
for d,_,fs in os.walk(I):
    for f in sorted(fs):
        p=os.path.relpath(d+'/'+f,I); h=subprocess.run(['git','-C',S+'wt_coord','show','HEAD:rebuild/include/'+p],capture_output=True)
        if not f.endswith('.h') or h.returncode: continue
        n+=1; a,b=rd(h.stdout.decode('latin1')),rd(open(d+'/'+f,encoding='latin1').read())
        if a!=b: bad+=1; print('LINE MOVED',p,'HEAD',[x for x in a if x not in b][:3],'kit',[x for x in b if x not in a][:3])
print('LINEPIN headers',n,'moved',bad)
