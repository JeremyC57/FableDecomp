# swnew.py KIT.. : new switch names of a kit's headers (in r/KIT/inc, not in the header at HEAD) that a landed file outside the kit defines or tests. cwd = a tree at the head. 0 hits expected.
import sys,re,os,glob,subprocess
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/'; RX=re.compile(r'\bFABLE_[A-Z0-9_]+\b')
g=subprocess.run(['git','grep','-nE',r'^\s*#\s*(define|if|ifdef|ifndef|elif).*FABLE_','HEAD','--','rebuild/src','rebuild/include','rebuild/tests'],capture_output=True,text=True,errors='replace').stdout
D={}
for l in g.splitlines():
    _,p,n,t=l.split(':',3)
    for s in set(RX.findall(t.split('//')[0])): D.setdefault(s,[]).append((p,n))
for K in sys.argv[1:]:
    R=L+'r/'+K+'/'; new=set()
    for h in glob.glob(R+'inc/**/*.h',recursive=True):
        b=os.path.relpath(h,R+'inc'); t=set(RX.findall(open(h,errors='replace').read())); p='rebuild/include/'+b
        o=set(RX.findall(open(p,errors='replace').read())) if os.path.exists(p) else set(); new|=t-o
    rows=set(open(R+'in.txt').read().split()) if os.path.exists(R+'in.txt') else set(); k=0
    for s in sorted(new):
        for p,n in D.get(s,[]):
            if re.sub(r'.*([0-9a-f]{8})(_test)?\.cpp',r'\1',p) in rows: continue
            if s in('FABLE_PORTABLE','FABLE_STATIC_ASSERT_AT','FABLE_STATIC_ASSERT','FABLE_FORCEINLINE','FABLE_FASTCALL'): continue
            k+=1; print('HIT',K,s,p,n)
    print(K,'new switch names',len(new),'hits',k)
