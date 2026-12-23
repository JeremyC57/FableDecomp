"""rescheck.py KDIR.. : land_check step 3b's table half before the checks: a renamed self (RENAMED.tsv) whose old spelling keeps a line in reloc_bindings.tsv at the same address"""
import sys,re,subprocess,os
B='LANEROOT/p9_b4/'; tab=[l.split('\t') for l in subprocess.run(['git','-C',B+'w2','--no-optional-locks','show','origin/FullDecomp:rebuild/oracles/reloc_bindings.tsv'],capture_output=True,text=True).stdout.splitlines()[1:]]
N=lambda s:re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s); T={}
for q in tab: T.setdefault((N(q[0]),q[1].lower()),[]).append(q[2] if len(q)>2 else '')
for k in sys.argv[1:]:
    o=B+k+'/out/'; rd=lambda f:[l.split('\t') for l in open(o+f).read().splitlines()[1:] if l.strip()] if os.path.exists(o+f) else []
    ok={q[0] for q in rd('RESIDUAL_OK.tsv')}; gone={(N(q[1]),q[2].lower()) for q in rd('TABLE_CHANGES.tsv') if q[0] in('delete','replace')}
    n=0
    for q in rd('RENAMED.tsv'):
        x=(N(q[0]),q[1].lower())
        if x in T and x not in gone and q[0] not in ok: n+=1; print(k,'LINE STAYS',q[1],T[x],q[0][:110])
    print(k,'rescheck',n)
