"""testinc.py TREE KITFOLDER...: tests outside a kit whose text (followed through includes) takes in a source or test the kit changes.
kit_tests.py does not run them, so they must be run by hand on the kit's stage. Headers are not followed (gate step 4b does that)."""
import sys,re,os
T=sys.argv[1]; B=os.path.join(T,'rebuild'); inc={}; byname={}
for top in ('src/compiled','tests'):
    for r,_,fs in os.walk(os.path.join(B,top)):
        for f in fs:
            if not f.endswith('.cpp'): continue
            p=os.path.relpath(os.path.join(r,f),B); byname.setdefault(f,[]).append(p)
            inc[p]=re.findall(r'^[ \t]*#[ \t]*include\s+"([^"]+\.cpp)"',open(os.path.join(r,f),encoding='latin-1').read(),re.M)
par={}
for p,l in inc.items():
    for x in l:
        for q in byname.get(os.path.basename(x),[]): par.setdefault(q,set()).add(p)
tot=set()
for K in sys.argv[2:]:
    K=K.rstrip('/'); st=os.path.join(K,'stage','rebuild')
    ch=[os.path.relpath(os.path.join(r,f),st) for r,_,fs in os.walk(st) for f in fs if f.endswith('.cpp')]
    rows=set(re.findall(r'\b[0-9a-f]{8}\b',open(K+'/rows.txt').read())) if os.path.exists(K+'/rows.txt') else set()
    seen=set(ch); q=list(ch)
    while q:
        for x in par.get(q.pop(),()):
            if x not in seen: seen.add(x); q.append(x)
    out=sorted({m[1] for x in seen if (m:=re.search(r'([0-9a-f]{8})_test\.cpp$',x))}-rows)
    tot|=set(out)
    if out: print(os.path.basename(K),'rows',len(rows),'outside tests',len(out),' '.join(out[:14]))
print('kits',len(sys.argv)-2,'files read',len(inc),'outside tests in all',len(tot)); open('/tmp/claude-0/s/912842151751/scratchpad/tmp1/testinc_all.txt','w').write('\n'.join(sorted(tot))+'\n')
