"""inlctl.py KIT : inline controls that a row source or header of the kit's stage has and HEAD's file has not (or has fewer times), and whether the part of the README
above "## 1" names the row together with the device. Asked for by account A, 2026-12-29. rc 1: a line NOT NAMED. HEAD is that of wt_coord."""
import sys,os,re,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad/'; K=S+'codex_review/kits/'+sys.argv[1]; W=S+'wt_coord'
PAT=[('noinline',r'__declspec\s*\(\s*noinline\s*\)|FABLE_NOINLINE'),('forceinline',r'__forceinline|FABLE_FORCEINLINE'),('inline_depth',r'#\s*pragma\s+inline_depth\s*\(\s*\d'),('auto_inline',r'#\s*pragma\s+auto_inline\s*\(\s*off'),('inline_recursion',r'#\s*pragma\s+inline_recursion'),('optimize',r'#\s*pragma\s+optimize\s*\(\s*"[a-z]+"')]
code=lambda t: re.sub(r'//[^\n]*|/\*.*?\*/','',t,flags=re.S)
top=open(K+'/README.md',errors='replace').read(); top=re.split(r'^## 1',top,flags=re.M)[0].lower()
paras=[p for p in top.split('\n') if p.strip()]; bad=n=0
for d,_,fs in os.walk(K+'/stage'):
    for f in sorted(fs):
        p=os.path.join(d,f); r=os.path.relpath(p,K+'/stage')
        if not re.search(r'\.(cpp|h|inl)$',f) or '/tests/' in r: continue
        new=code(open(p,errors='replace').read()); a=(re.findall(r'([0-9a-f]{8})\.cpp$',f) or [''])[0]
        q=subprocess.run(['git','-C',W,'show','HEAD:'+r],capture_output=True); old=code(q.stdout.decode(errors='replace')) if q.returncode==0 else ''
        if not old and a:   # the row's file has another name at HEAD
            l=subprocess.run(['git','-C',W,'ls-files','rebuild/src/*%s.cpp'%a],capture_output=True,text=True).stdout.split()
            if l: old=code(subprocess.run(['git','-C',W,'show','HEAD:'+l[0]],capture_output=True).stdout.decode(errors='replace'))
        for name,pat in PAT:
            x,y=len(re.findall(pat,new)),len(re.findall(pat,old))
            if x<=y: continue
            n+=1; key=a or f.lower(); ok=any(key in t and name in t for t in paras); bad+=not ok
            print('%s %s %s %d -> %d'%('named    ' if ok else 'NOT NAMED',key,name,y,x))
print('INLCTL %s: %d new inline controls, %d not named on top'%(sys.argv[1],n,bad)); sys.exit(1 if bad else 0)
