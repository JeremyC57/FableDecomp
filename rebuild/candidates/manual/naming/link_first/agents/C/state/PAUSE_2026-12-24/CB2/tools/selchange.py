"""selchange.py CMPDIR ROW[=NEWNAME]...: COMDAT selection of the row's own function in <row>.head.obj and <row>.new.obj (EXTRA_RULES 2026-12-23, gate step 7d SELECTION_CHANGE)"""
import sys,os,struct
D=sys.argv[1]; A=sys.argv[2:]; sys.argv=[sys.argv[0],D]; sys.path.insert(0,os.environ['L']+'/tools')
import cmpcopies as C
P_,_=C.CP.pairs((os.environ.get('HT') or C.W+'_h'),os.environ['CENSUS_CACHE'],ent=C.ent)
NM={0:'none',1:'NODUPLICATES',2:'ANY',3:'SAME_SIZE',4:'EXACT_MATCH',5:'ASSOCIATIVE',6:'LARGEST'}
def sel(p,name):
    d=open(p,'rb').read(); _,ns,_,sp,n,os_,_=struct.unpack_from('<HHIIIHH',d,0); st=sp+18*n
    nm=lambda b: d[st+struct.unpack_from('<I',b,4)[0]:].split(b'\0',1)[0].decode('latin1') if b[:4]==b'\0\0\0\0' else b.rstrip(b'\0').decode('latin1')
    i=0; aux={}; r=None
    while i<n:
        e=d[sp+18*i:sp+18*i+18]; v,s,t,c,x=struct.unpack_from('<IhHBB',e,8)
        if c==3 and x and v==0: aux[s]=d[sp+18*(i+1)+14]
        if s>0 and C.N(nm(e[:8]))==C.N(name): r=s
        i+=1+x
    return None if r is None else aux.get(r,0)
u=0
for q in A:
    a,_,nn=q.partition('='); o=P_.get(a+'#self')
    try: x,y=sel('%s/%s.head.obj'%(D,a),o),sel('%s/%s.new.obj'%(D,a),nn or o)
    except Exception as e: print('NOT MEASURED',a,repr(e)[:100]); continue
    if x==y: u+=1
    else:
        n=nn or o; print('SELECTION_CHANGE',a,NM.get(x,x),'->',NM.get(y,y),'(own rule)' if n[:4] in('??_G','??_E') or '@?$' in n or n.startswith('??$') else 'NEEDS STATEMENT',n[:140])
print('unchanged',u,'of',len(A))
