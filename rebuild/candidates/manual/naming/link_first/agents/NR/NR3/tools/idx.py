import os,sys,pickle,csv,gzip,json,glob,hashlib,collections,struct
S=os.environ['S'];W=S+'/wt_p2';N=S+'/nr/NR3'
sys.path.insert(0,W+'/tools/decomp_pipeline/linux_lane/lane_tools/symbol_map');os.environ['REPO']=W
os.environ['OUT']='/tmp'
import capstone
import importlib.util
sys.argv=[sys.argv[0],N]
import match_bytes as mb
R=mb.Img(os.environ['FABLE_EXE'])
I=pickle.load(open(S+'/gen1/idx_new/idx.pkl','rb'))
print({k:type(v).__name__+str(len(v)) if hasattr(v,'__len__') else '' for k,v in I.items()})
rows=[r['address'] for r in csv.DictReader(open(N+'/ROWS.tsv'),delimiter='\t')]
size=I['size'];
print(list(size.items())[:2], list(I['xcall'].items())[:2], list(I['xabs'].items())[:2], list(I['vslots'].items())[:2])
for a in rows[:3]: print(a,size.get(a),size.get(int(a,16)))
