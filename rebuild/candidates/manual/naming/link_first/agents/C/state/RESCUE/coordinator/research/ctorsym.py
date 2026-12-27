"""ctorsym.py OBJ REGEX: symbols that match, defined or not, and the selection of their section (1 = strong duplicate stop, 2 = pick any)"""
import sys,struct,re
b=open(sys.argv[1],'rb').read(); n,_,p,c=struct.unpack_from('<HIII',b,2); st=p+18*c; sel={}; out=[]; i=0
while i<c:
    r=b[p+18*i:p+18*i+18]; z,o=struct.unpack_from('<II',r); nm=(b[st+o:b.index(b'\0',st+o)] if z==0 else r[:8].rstrip(b'\0')).decode('latin1')
    v,s,t,cl,a=struct.unpack_from('<IhHBB',r,8)
    if cl==3 and a and v==0 and s>0 and s not in sel: sel[s]=b[p+18*(i+1)+14]
    if re.search(sys.argv[2],nm): out.append((nm,s))
    i+=1+a
for nm,s in out: print('DEFINED sel',sel.get(s),nm[:120]) if s>0 else print('extern',nm[:120])
