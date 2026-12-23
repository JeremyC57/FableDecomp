"""hdrdebt.py : shared_header_redefinitions (the lander's reading) of every P row, landed text against edited text"""
import glob,json
from common import *
sys.path.insert(0,W+'/tools/decomp_pipeline')
import verify_and_land as V
I=src_index();n=0
for g in ['P%d'%k for k in range(1,11)]:
    for a in sorted({json.loads(l)['row'] for l in open(ME+'/edits/%s.jsonl'%g)}):
        o=set(V.shared_header_redefinitions(open(I[a],errors='replace').read()));p=ME+'/tmp/final/%s/%s'%(g,os.path.basename(I[a]))
        x=set(V.shared_header_redefinitions(open(p,errors='replace').read()))
        if x-o:n+=1;print(g,a,'new',[c for c,_ in x-o],'gone',[c for c,_ in o-x])
print('rows with a new local model of a class that has a shared header',n)
