"""cplan.py ADDR... : files of agents/C/plans on origin/FullDecomp-C (and FullDecomp) that name the address, without the survey files; with the first line"""
import subprocess,sys,re,collections
D=collections.defaultdict(set)
for b in ('origin/FullDecomp-C','origin/FullDecomp'):
    for i in range(0,len(sys.argv[1:]),60):
        r=subprocess.run(['git','grep','-nE','|'.join(sys.argv[1:][i:i+60]),b,'--','*agents/C/plans*'],capture_output=True).stdout.decode('utf-8','replace')
        for l in r.split('\n'):
            m=re.match(r'[^:]+:.*?plans/([^:]+):\d+:(.*)',l)
            if not m or re.search('R2/match/|USED_COPIES/|CLASS_TABLES',m[1]): continue
            for a in sys.argv[1:]:
                if a in m[2] or a in m[1]: D[a].add((m[1],m[2].replace('\t',' | ')[:150]))
for a in sys.argv[1:]:
    q=sorted(D.get(a,())); fs=sorted({x[0] for x in q}); print(a,'-' if not q else ' '.join(fs)[:200]+' :: '+q[0][1])
