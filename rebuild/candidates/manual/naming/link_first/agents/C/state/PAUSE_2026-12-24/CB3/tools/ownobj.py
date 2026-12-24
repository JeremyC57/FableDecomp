# ownobj.py HEADOBJ NEWOBJ NAME: own function in two objects: bytes and relocations (place, type, symbol)
import sys,os
sys.path[:0]=[os.environ['LT']+'/naming_batch',os.environ['LT']+'/coordinator']
import decl_check as DC
def g(p):
    s,y=DC.read(p); i=[i for k,i in DC._key(s).items() if str(k[2])==sys.argv[3] and k[1].startswith('.text')][0]; return bytes(s[i]['raw']),{(a,c):y[b]['name'] for a,b,c in s[i]['rel']}
a,b=g(sys.argv[1]),g(sys.argv[2]); d=[(hex(k[0]),a[1][k],b[1].get(k)) for k in a[1] if a[1][k]!=b[1].get(k)]
print('SAME' if a[0]==b[0] and set(a[1])==set(b[1]) else 'DIFFERS',len(a[0]),len(b[0]),d)
