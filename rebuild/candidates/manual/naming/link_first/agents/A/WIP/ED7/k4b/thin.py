"""thin.py : the three thin rows of 0x0041C090 that the kit does not change, on the unit's new object: bytes against Fable.exe and their landed tests. -> log_thin.txt"""
import os,sys,glob,subprocess; K=os.path.dirname(os.path.abspath(__file__)); W=os.environ['W'].rstrip('/')+'/'; os.environ['K']=K; sys.argv=['x']*3; sys.path[:0]=[os.environ['KEEP'],os.environ['S']+'/oc/pyemu']
from lib7 import funcs; import copies7 as Z7
S={l.split('\t')[0]:l.split('\t')[1] for l in open(W+'rebuild/oracles/self_symbols.tsv') if '\t' in l}; F=funcs(K+'/o/0041c090.obj')
for a in ('0041c0e0','0041c150','0041c700'):
    v=F[S[a]]; t=glob.glob(W+'rebuild/tests/00/41/*_%s_test.cpp'%a)[0]; q=subprocess.run(['python3',os.environ['KEEP']+'/runtest.py',K+'/o/0041c090.obj',t,a+'_TEST PASS',K+'/w_'+a],capture_output=True,text=True).stdout.strip()
    print(a,S[a],len(v[1]),'bytes',Z7.eq(v[1],v[2],int(a,16)) or 'equal to Fable.exe','|',q)
# the same three functions in the unit's object of the head (h_0041c090.obj, home_report.py) and in the new one
G=funcs(K+'/o/h_0041c090.obj')
for a in ('0041c0e0','0041c150','0041c700'): x,y=G[S[a]],F[S[a]]; print(a,'head unit object against new unit object: selection',x[0],y[0],'| bytes and relocations','equal' if (bytes(x[1]),x[2])==(bytes(y[1]),y[2]) else 'DIFFER')
