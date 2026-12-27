"""claims3.py ADDR... : claims of these rows on the three branches (COORDINATION_CLAIMS.tsv, ROWS_TABLES_B.tsv, ROWS.tsv); prints the LAST claim line per branch"""
import sys,subprocess,re
E='rebuild/candidates/manual/naming/link_first/name_risk/research/editors/'
A=[a.lower() for a in sys.argv[1:]]; D={}
for b in ('FullDecomp','FullDecomp-B','FullDecomp-C'):
    for f in ('rebuild/candidates/manual/COORDINATION_CLAIMS.tsv',E+'ROWS_TABLES_B.tsv',E+'ROWS.tsv'):
        r=subprocess.run(['git','show','origin/%s:%s'%(b,f)],capture_output=True)
        if r.returncode: continue
        for l in r.stdout.decode('utf-8','replace').split('\n'):
            for a in set(x.lower() for x in re.findall(r'[0-9a-fA-F]{8}',l.split('\t')[2 if 'CLAIMS' in f and l.count('\t')>2 else 0]))&set(A): D.setdefault(a,{})[(b,f.split('/')[-1])]=(lambda q:' | '.join([q[0],q[1],q[4],q[5][:110]]) if 'CLAIMS' in f and len(q)>5 else l.replace('\t',' | ')[:120])(l.split('\t'))
for a in A:
    q=D.get(a,{}); print(a,'free' if not q else ''); 
    for k,v in q.items(): print('   ',k[0],k[1],':',v)
