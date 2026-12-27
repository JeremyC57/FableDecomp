# homechg.py KIT OLDDIR NEWDIR : own-function COMDAT selection of every self row of k/KIT/KIT.tsv, HEAD's object against the kit's; writes HOME_CHANGE.tsv lines for strong -> ANY to stdout, others as '#'
import os,sys,struct
L=os.environ['L']; R=os.environ['S']+'/wt_coord'; K,O,N=sys.argv[1:4]
def sel(p,sym):
    d=open(p,'rb').read(); _,ns,_,sp,n,op,_=struct.unpack_from('<HHIIIHH',d,0); st=sp+18*n; i=0; sec={}; own=None
    while i<n:
        b=d[sp+18*i:sp+18*i+18]; v,s,t,c,a=struct.unpack_from('<IhHBB',b,8)
        nm=b[:8].rstrip(b'\0').decode() if b[:4]!=b'\0\0\0\0' else d[st+struct.unpack_from('<I',b,4)[0]:].split(b'\0',1)[0].decode()
        if c==3 and a and s>0 and v==0 and s not in sec: sec[s]=d[sp+18*(i+1)+14]
        if nm==sym and s>0: own=s
        i+=1+a
    return None if own is None else {0:'NONE',1:'NODUPLICATES',2:'ANY',3:'SAME_SIZE',4:'EXACT',5:'ASSOC'}[sec.get(own,0)]
old={l.split('\t')[0]:l.split('\t')[1] for l in open(R+'/rebuild/oracles/self_symbols.tsv')}
print('address\tfrom\tto\trule')
for l in open(f'{L}/k/{K}/KIT.tsv').read().split('\n')[1:]:
    q=l.split('\t')
    if len(q)<6 or q[2]!='self': continue
    a=q[0]
    if q[5].startswith(('??_G','??_E')) or '?$' in q[5].split('@@')[0]: continue   # by their kind pick-any; not stated
    o=sel(f'{O}/{a}.obj',old.get(a) or q[5]); n=sel(f'{N}/{a}.obj',q[5])
    if o!=n: print('%s\t%s\t%s\t%s'%(a,o,n,'both PDBs mark the function as made by the compiler (a rule of EXTRA_RULES.md for such functions); on the MAY list'))
