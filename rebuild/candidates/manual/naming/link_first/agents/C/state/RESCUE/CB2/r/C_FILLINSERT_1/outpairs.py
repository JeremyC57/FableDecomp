"""outpairs.py : rows outside the kit that a changed header reaches (EQUIV.tsv of the build) and whose object takes another name -> PAIRS_ADD.tsv lines (row, old, new, home)"""
import os,struct,glob,re
S='/tmp/claude-0/s/912842151751/scratchpad'; L=S+'/lanes/CB2'; R=L+'/r/C_FILLINSERT_1'; O=L+'/w_C_FILLINSERT_1/C_FILLINSERT_1/_work/obj'
def syms(p):
    b=open(p,'rb').read(); ps,n=struct.unpack_from('<II',b,8); st=ps+18*n; out={}; i=0
    while i<n:
        r=b[ps+18*i:ps+18*i+18]; nm=r[:8]
        if nm[:4]==b'\0\0\0\0': o=struct.unpack_from('<I',nm,4)[0]; nm=b[st+o:b.index(b'\0',st+o)]
        nm=nm.rstrip(b'\0').decode('latin-1'); sec,=struct.unpack_from('<h',r,12); cl=r[16]
        if cl==2: out[nm]=sec
        i+=1+r[17]
    return out
K=set(open(R+'/in.txt').read().split()); home={}
for l in open(R+'/b_pairs.tsv'):
    q=l.rstrip('\n').split('\t')
    if len(q)>3: home[(q[1],q[2])]=q[3]
for l in open(R+'/b_ren.txt'):
    a,n=l.strip().split('=',1)
    if '_M_fill_insert' in n and a in K: home[(n.replace('@@QAEX','@@IAEX'),n)]=a
rows=[l.split('\t')[0] for l in open(L+'/w_C_FILLINSERT_1/C_FILLINSERT_1/_work/EQUIV.tsv') if re.match('[0-9a-f]{8}\t',l)]
out=[]; same=0; miss=[]
for a in sorted(set(rows)-K):
    h,n=O+'/%s.head.obj'%a,O+'/%s.new.obj'%a
    if not (os.path.exists(h) and os.path.exists(n)): miss.append(a); continue
    sh,sn=syms(h),syms(n); lost=sorted(set(sh)-set(sn)); new=sorted(set(sn)-set(sh))
    if not lost and not new: same+=1; continue
    for x in lost:
        y=x.replace('@@IAEX','@@QAEX'); assert y in new,(a,x,new); new.remove(y); out.append((a,x,y,home[(x,y)],sh[x],sn[y]))
    assert not new,(a,new)
open(R+'/PAIRS_ADD.tsv','w').write(''.join('\t'.join(t[:4])+'\n' for t in out))
print('outside',len(set(rows)-K),'same',same,'no object',miss)
for t in out: print(t[0],t[3],'sections',t[4:],t[1][:70])
