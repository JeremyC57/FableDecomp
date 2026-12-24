# restage_files.py KIT TREE: copies every staged file of KIT from TREE when the text differs, and renews sha1 / lines in FILES.tsv
import sys,os,hashlib,shutil
K=os.environ['KITS']+'/'+sys.argv[1]; T=sys.argv[2]; l=open(K+'/FILES.tsv',newline='').read(); nl='\r\n' if '\r\n' in l else '\n'; o=[]
for i,x in enumerate(l.rstrip('\n').replace('\r','').split('\n')):
    q=x.split('\t')
    if i and q[4]!='delete':
        a=open(T+'/'+q[0],'rb').read(); s=K+'/stage/'+q[0]
        if a!=open(s,'rb').read():
            n0=open(s,'rb').read(); print(q[0],q[2],n0.count(b'\n'),'->',a.count(b'\n')); open(s,'wb').write(a); q[1]=hashlib.sha1(a).hexdigest(); q[2]=str(int(q[2])+a.count(b'\n')-n0.count(b'\n'))
    o.append('\t'.join(q))
open(K+'/FILES.tsv','w',newline='').write(nl.join(o)+nl)
