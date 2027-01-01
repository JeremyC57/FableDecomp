"""diffobj.py NEW OLD ROWSFILE : per row object: own (Main / strong) function bytes equal; functions gone, new, changed (local labels $L/$S ignored); for changed/new: home by self_symbols"""
import sys,os,re
S=os.environ['S']; A=sys.argv[:]; src=open(S+'/keep/ED6/cmp3.py').read(); sys.argv=['x']; exec(src[:src.index('\nimport re')])
SE={}
for f,i,j in(('self_symbols',1,0),('reloc_bindings',0,1)):
    for l in open(S+'/wt_ed2/rebuild/oracles/%s.tsv'%f,encoding='latin1'):
        q=l.rstrip('\n').split('\t')
        if len(q)>1: SE.setdefault(q[i],q[j])
nz=lambda v:tuple(tuple((x[0],re.sub(r'^\$[LS]\d+','$',x[1])) for x in e) if isinstance(e,(list,tuple)) else bytes(e) if isinstance(e,(bytes,bytearray)) else e for e in v)
ln=lambda v:[len(x) for x in v if isinstance(x,(bytes,bytearray))][0]
for a in open(A[3]).read().split():
    try: n,o=funcs(A[1]+'/%s.obj'%a),funcs(A[2]+'/%s.obj'%a)
    except FileNotFoundError as e: print(a,'NO OBJECT',e.filename); continue
    st=[k for k in n if n[k][0]!=2 or k in o and 0]; ch=[k for k in n if k in o and nz(n[k])!=nz(o[k])]
    print(a,'functions',len(n),len(o),'strong equal',[ (k[:60],nz(n[k])==nz(o[k]) if k in o else 'NEW') for k in n if n[k][0] in(0,1)][:3])
    for t,L in(('gone',[k for k in o if k not in n]),('new',[k for k in n if k not in o]),('changed',ch)):
        for k in L: print('   ',t,(str(ln(o[k])) if k in o else '-')+'>'+(str(ln(n[k])) if k in n else '-'),SE.get(k,'no home'),k[:150])
