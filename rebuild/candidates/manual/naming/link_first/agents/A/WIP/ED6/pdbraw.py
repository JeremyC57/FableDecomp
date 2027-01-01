"""pdbraw.py NAME.. : raw search of a text in the three .pdb files, the first different strings that hold it"""
import os,sys
S=os.environ['S']
for k in('FableWin.pdb','Ego_r.pdb','Ego_d.pdb'):
    m=open(S+'/pdb/debug tlc/'+k,'rb').read(); print('==',k)
    for n in (x.encode() for x in sys.argv[1:]):
        seen=[]; i=m.find(n); c=0
        while i>=0 and len(seen)<4 and c<4000:
            c+=1; s=i
            while s>i-90 and 32<m[s-1]<127: s-=1
            e=m.find(b'\0',i,i+300); t=m[s:min(e if e>0 else i+150,i+150)].decode('latin1')
            if t not in seen: seen.append(t)
            i=m.find(n,i+len(n))
        print('  ',n.decode(),'|',' || '.join(seen)[:380] if seen else '-')
