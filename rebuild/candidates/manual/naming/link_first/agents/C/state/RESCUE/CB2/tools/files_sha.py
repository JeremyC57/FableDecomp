# files_sha.py KIT : sha1 and line column of FILES.tsv set from the stage files (after a comment-only correction); prints the changed ones
import sys,hashlib
X='/tmp/claude-0/s/912842151751/scratchpad/codex_review/kits/%s/'%sys.argv[1]; o=[]; n=0
for i,l in enumerate(open(X+'FILES.tsv')):
    f=l.rstrip('\n').split('\t')
    if i:
        b=open(X+f[3],'rb').read(); h=hashlib.sha1(b).hexdigest(); c=(b.count(b'\n'),b.count(b'\n')+1)
        if int(f[2]) not in c: d=len(b.splitlines()); print('lines',f[0][-14:],f[2],'->',d); f[2]=str(d)
        if h!=f[1]: n+=1; print('sha',f[0][-14:]); f[1]=h
    o.append('\t'.join(f)+'\n')
open(X+'FILES.tsv','w').writelines(o); print('changed',n)
