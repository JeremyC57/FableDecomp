"""testinc2.py KIT.. : tests in wt_cb2_g that include (directly) the source or the test of a row in r/KIT/in.txt, or its .cpp by address, and do not belong to a row of the kit: the kit can break them, and no step of kit_tests.py runs them"""
import sys,re,os
S='/tmp/claude-0/s/912842151751/scratchpad'; T=S+'/wt_cb2_g/rebuild/tests'; I={}
for r,_,fs in os.walk(T):
    for f in fs:
        m=re.search(r'([0-9a-f]{8})_test\.cpp$',f)
        if not m: continue
        for x in re.findall(r'#include\s+"[^"]*?([0-9a-f]{8})(_test)?\.cpp"',open(os.path.join(r,f),encoding='latin-1').read()):
            if x[0]!=m[1]: I.setdefault(x[0],set()).add(m[1])
for K in sys.argv[1:]:
    rows=set(open(S+'/lanes/CB2/r/'+K+'/in.txt').read().split()); h={a:sorted(I.get(a,set())-rows) for a in rows if I.get(a,set())-rows}
    print(K,'rows',len(rows),'outside tests that include one of them',sum(map(len,h.values())),' '.join(a+'<-'+','.join(b) for a,b in sorted(h.items())))
