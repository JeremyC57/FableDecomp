"""addhdr.py KIT ROOT HEADER...: a kit's new headers (ROOT/HEADER, HEADER as engine/X.h) into $KITS/KIT/stage and FILES.tsv as `add` lines; run by build_check.sh after finish.py (file k/KIT/newhdr.txt: ROOT, then the headers)"""
import os,sys,hashlib
K=os.environ['KITS']+'/'+sys.argv[1]; f=K+'/FILES.tsv'; T=open(f).read().rstrip('\n').split('\n')
for h in sys.argv[3:]:
    p='rebuild/include/'+h; d=open(sys.argv[2]+'/'+h,'rb').read(); assert not os.path.exists(os.environ['W']+'/'+p),'not new at the base: '+p
    os.makedirs(os.path.dirname(K+'/stage/'+p),exist_ok=True); open(K+'/stage/'+p,'wb').write(d)
    T=[x for x in T if x.split('\t')[0]!=p]+['\t'.join((p,hashlib.sha1(d).hexdigest(),str(d.count(b'\n')),'stage/'+p,'add',''))]
open(f,'w').write('\n'.join(T)+'\n'); print('new headers',len(sys.argv)-3)
