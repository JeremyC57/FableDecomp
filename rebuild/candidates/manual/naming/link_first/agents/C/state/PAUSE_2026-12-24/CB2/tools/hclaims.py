"""hclaims.py HEADER...: every claim line of any account that names the file (newest last), local file + both origin branches"""
import subprocess,sys,re
R='/home/user/FableDecomp';C='rebuild/candidates/manual/COORDINATION_CLAIMS.tsv'
T=[open(R+'/'+C).read()]+[subprocess.run(['git','-C',R,'show',r+':'+C],capture_output=True,text=True).stdout for r in('origin/FullDecomp','origin/FullDecomp-B')]
for h in sys.argv[1:]:
    s={}
    for t in T:
        for l in t.split('\n'):
            q=l.split('\t')
            if len(q)>4 and re.search(r'(^|[/, ])'+re.escape(h)+r'($|[, ])',q[2]): s[(q[1],q[0],q[4].strip(),(q[5] if len(q)>5 else '')[:90])]=1
    o=[k for k in s if k[0]!='C']; print(h,'C' if any(k[0]=='C' for k in s) else 'NO CLAIM OF C','| others:',sorted(o) if o else '-')
