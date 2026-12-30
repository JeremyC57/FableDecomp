# joint.py KIT HEADERPATH: after a joint header text went into the stage: its line in FILES.tsv (sha, lines, base = landed file); all other bases against origin/FullDecomp; prints bad N
import sys,hashlib,subprocess
k='SCRATCH/codex_review/kits/'+sys.argv[1]; J=sys.argv[2:]; f=k+'/FILES.tsv'; L=open(f).read().split('\n'); bad=0
for i,l in enumerate(L):
    c=l.split('\t')
    if len(c)<6 or c[0]=='staged_path': continue
    r=subprocess.run(['git','show','origin/FullDecomp:'+c[0]],capture_output=True); h=hashlib.sha1(r.stdout).hexdigest() if r.returncode==0 else '-'
    b=open(k+'/stage/'+c[0],'rb').read() if c[3].startswith('stage/') else None
    if c[0] in J: c[1]=hashlib.sha1(b).hexdigest(); c[2]=str(b.count(b'\n')); c[5]=h; L[i]='\t'.join(c); print(L[i])
    else:
        if c[5]!=h and not(h=='-' and len(c[5])<40): bad+=1; print('BASE',c[0],c[5][:10],h[:10])
        if b is not None and hashlib.sha1(b).hexdigest()!=c[1]: bad+=1; print('SHA',c[0])
open(f,'w').write('\n'.join(L)); print('bad',bad)
