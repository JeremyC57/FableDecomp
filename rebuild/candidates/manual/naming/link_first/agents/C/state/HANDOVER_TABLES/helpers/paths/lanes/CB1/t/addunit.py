# addunit.py KIT PATCH ROW:LEAF...: add rows whose text changes and whose names do not (units) to a finished kit folder
import hashlib
from lib import *
sys.path.insert(0,LT+'/coordinator/kit'); import hdr_gate as HG
k,pf=sys.argv[1:3]; K=os.environ['KITS']+'/'+k; ap=lambda f,l: open(K+'/'+f,'a').write(l+'\n')
for f in('FILES.tsv','LEAFEQ.tsv','OWNERS.tsv','SELF_SYMBOLS.tsv','rows.txt','HDR_AS_HEAD.txt'):
    b=open(K+'/'+f,'rb').read(); assert b[-1:]==b'\n' or not b,f
subprocess.run(['git','apply',pf],cwd=W,check=True)
try:
    for x in sys.argv[3:]:
        a,_,l=x.partition(':'); p=src(a); t=open(W+'/'+p,'rb').read(); d=K+'/stage/'+p; os.makedirs(os.path.dirname(d),exist_ok=True); open(d,'wb').write(t)
        ap('FILES.tsv','\t'.join((p,hashlib.sha1(t).hexdigest(),str(t.count(b'\n')),'stage/'+p,'replace',hashlib.sha1(subprocess.run(['git','show','HEAD:'+p],cwd=W,capture_output=True).stdout).hexdigest())))
        ap('LEAFEQ.tsv',a+'\t'+l+'\t'+l); ap('OWNERS.tsv',a+'\t'+l); ap('SELF_SYMBOLS.tsv',a+'\t'+l+'\tRELOCATION_MATCH\t'+l); ap('rows.txt',a); hb=head(p); w=HG.warnings(hb,p,HG.module_of(p,HG.catalog())); ap('HDR_AS_HEAD.txt',a) if w else None; print('added',a,'header warnings at HEAD:',len(w or []))
finally: subprocess.run(['git','checkout','-q','--','.'],cwd=W)
