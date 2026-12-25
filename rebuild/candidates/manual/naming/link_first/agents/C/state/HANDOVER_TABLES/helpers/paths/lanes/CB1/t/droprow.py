# droprow.py KIT ROW: take a row out of a finished kit folder: every table line keyed on it, its staged files, logs/HAND.tsv lines
import sys,os,re,glob
K=os.environ['KITS']+'/'+sys.argv[1]; a=sys.argv[2]
for f in glob.glob(K+'/*.tsv')+glob.glob(K+'/*.txt')+[K+'/logs/HAND.tsv']:
    t=open(f).read(); l=t.split('\n'); q=[x for x in l if not re.search(a,x,re.I)]
    if len(q)!=len(l): open(f,'w').write('\n'.join(q)); print(os.path.basename(f),len(l)-len(q))
for d,_,fs in os.walk(K+'/stage'):
    for f in fs:
        if a in f: os.unlink(d+'/'+f); print('rm',f)
