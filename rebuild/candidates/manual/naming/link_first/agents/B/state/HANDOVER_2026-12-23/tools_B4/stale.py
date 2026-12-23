"""stale.py KIT.. : staged files of a kit whose HEAD content (FILES.tsv column 6) is not that of origin/FullDecomp any more; for a kit that is not built: its row sources and headers changed since the base BASE=<commit>"""
import sys,subprocess,hashlib
W='LANEROOT/p9_b4/w2'; g=lambda *a: subprocess.run(['git','-C',W,'--no-optional-locks',*a],capture_output=True)
for k in sys.argv[1:]:
    n=0; bad=[]
    for l in open('LANEROOT/codex_review/kits/%s/FILES.tsv'%k).read().split('\n'):
        q=l.split('\t')
        if len(q)<5 or not q[0].startswith(('rebuild/','ghidra_out/','tools/')): continue
        n+=1; r=g('show','origin/FullDecomp:'+q[0])
        if q[4]=='add':
            if r.returncode==0: bad.append((q[0],'exists now'))
        elif r.returncode or (len(q)>5 and q[5] and hashlib.sha1(r.stdout).hexdigest()!=q[5]): bad.append((q[0],'changed'))
    print(k,n,'staged files,',len(bad),'stale',*bad)
