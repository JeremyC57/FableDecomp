import os,sys; S=os.environ['S']; X=sys.argv[1]; K=S+'/codex_review/kits/%s/'%X; O=S+'/lanes/ED2/work_%s/obj/'%X; ow=dict(l.rstrip('\r\n').split('\t')[:2] for l in open(K+'OWNERS.tsv') if l[:2]=='00')
sf=S+'/lanes/ED2/work_%s/LINES.tsv'%X; old={q[0]:q[2] for q in (l.split('\t') for l in open(sf).read().splitlines()[1:]) if q[4]=='self' and q[0]==q[1]} if os.path.exists(sf) else {}
rows=open(K+'rows.txt').read().split(); miss=[r for r in rows if r not in ow]; print(len(rows),'rows; without a line in OWNERS:',miss); out=open(sys.argv[2],'w')
for r in rows:
    if r in miss: continue
    h,n=O+r+'.head.obj',O+r+'.new.obj'; assert os.path.exists(h) and os.path.exists(n),r; out.write('\t'.join((r,h,n,old.get(r,ow[r]),ow[r]))+'\n')
