"""uwinput.py INPUT.. : unwindself.py before a build: a SELF_SYMBOLS.tsv is made from the input's KIT.tsv (side self) and HAND.tsv (row = target), then the coordinator's check runs."""
import sys,os,subprocess
S='SCRATCH/swarm/'; O=[]
for i in sys.argv[1:]:
    i=i.rstrip('/'); k=os.path.basename(i); d=S+'tmp/uw/'+k; os.makedirs(d,exist_ok=True); n={}
    for l in open(i+'/KIT.tsv',encoding='latin1').read().split('\n')[1:]:
        q=l.split('\t')
        if len(q)>5 and q[2]=='self': n[q[0]]=q[5]
    for l in open(i+'/HAND.tsv',encoding='latin1').read().split('\n')[1:]:
        q=l.rstrip('\r').split('\t')
        if len(q)>3 and q[0]==q[3]: n[q[0]]=q[2]
    open(d+'/SELF_SYMBOLS.tsv','w',encoding='latin1').write(''.join('%s\t%s\n'%x for x in sorted(n.items()))); O.append(d)
sys.exit(subprocess.run(['python3',S+'unwindself.py',*O]).returncode)
