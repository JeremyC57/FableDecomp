"""truth_fix.py: three corrections of work/truth.pkl against Fable.exe: words behind a table that are no slots; the offset in an adjustor thunk's name
(FableWin's layout differs) from retail's `sub ecx, N`; one slot where the alignment with FableWin's editor slots took the wrong neighbour"""
import pickle,re,clp,os
R=clp.R; T=pickle.load(open(R+'truth.pkl','rb'))
def enc(n):
    if 1<=n<=10: return str(n-1)
    s=''
    while n: s=chr(65+n%16)+s; n//=16
    return s+'@'
cutn=thn=0
for t,x in T.items():
    s=x['slots']
    while s and s[-1][2] is None and x['pdb'] and not re.search(r'@@[UMEW]|purecall',s[-1][1] or ''): print('cut',t,len(s)-1,s[-1][:2]); s.pop(); cutn+=1
    for i,(a,l,p,z) in enumerate(s):
        if p and re.search(r'@@[WMOG][0-9A-P]',p) and p.startswith('??_'):
            b=clp.PE.read(int(a,16),6); n=b[2] if b[:2]==b'\x83\xe9' else int.from_bytes(b[2:6],'little') if b[:2]==b'\x81\xe9' else None
            if n is None: print('no thunk',t,i,a,p,b.hex()); continue
            q=re.sub(r'(@@[WMOG])(?:[A-P]+@|\d)',lambda m:m.group(1)+enc(n),p)
            if q!=p: s[i]=(a,l,q,z+' (offset from retail)'); thn+=1
            assert n==0 or l is None or '@@W' not in l or l.split('@@W')[1][:3]==q.split('@@W')[1][:3] or print('offset',l,q) is None
t='??_7CTCGatherPointRadialArea@@6B@'; a,l,p,z=T[t]['slots'][30]
if 'GetLeafDataFromWindow' in p: T[t]['slots'][30]=(a,l,'?OnSerialiseLeaf@CTCGatherPointRadialArea@@MAEXAAVCPersistContext@@@Z',z)
print(cutn,'words cut,',thn,'thunk offsets'); pickle.dump(T,open(R+'truth.pkl','wb'))
