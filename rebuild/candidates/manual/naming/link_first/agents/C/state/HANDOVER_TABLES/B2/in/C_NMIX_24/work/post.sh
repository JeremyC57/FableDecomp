# post.sh : after run6b.py: selections, used copies, gate 4c / 4d on out6b, alignment, access letters
source SCRATCH/lanes/CD2/nm24/env.sh; cd $X; bash tabn.sh; python3 - <<'P'
import os,re,pickle
X=os.environ['X']+'/'; I=os.environ['I']+'/'; rows=open(X+'out/rowsall.txt').read().split(); O={}
S_={l.split('\t')[0]:l.split('\t')[1] for l in open(X+'ahead/kit/SELF_SYMBOLS.tsv').read().split('\n') if l}
P=pickle.load(open(X+'ahead/P.pkl','rb'))[0]
for r in rows:
    f=X+'out/ksrc/%s.cpp'%r; m=re.search(r'^// Leaf:\s*(\S+)',open(f).read(),re.M) if os.path.exists(f) else None; O[r]=S_.get(r) or (m[1] if m else P[r+'#self'])
H={}
for l in open(I+'HAND.tsv').read().split('\n')[1:]:
    q=l.split('\t')
    if len(q)>3 and q[0]==q[3]: H[q[0]]=q[1]
open(X+'out/measure.tsv','w').write(''.join('\t'.join((r,X+'obj/h/%s.obj'%r,X+'obj/n/%s.obj'%r,H.get(r) or P.get(r+'#self') or O[r],O[r]))+'\n' for r in rows))
P
(cd $T; python3 $LT/coordinator/kit/home_change.py --report $I $X/out/measure.tsv > $X/out/sel.txt 2>&1; echo "home_change rc $?"); cut -c1-170 out/sel.txt | tail -20
rm -rf ov/uk; mkdir -p ov/uk/h ov/uk/n; cp obj/h/*.obj ov/uk/h/; cp obj/n/*.obj ov/uk/n/; for v in h n; do (cd $N; W=$N FABLE_ROOT=$N FABLE_REPO=$N PYTHONPATH=$S/lanes/CB1/t nice -n 19 python3 $S/lanes/CB1/t/usedcopies.py --all $X/ov/uk/$v $X/out/rowsall.txt > $X/out/uk_$v.txt 2>&1); echo "$v used $(grep -c USED out/uk_$v.txt) unused $(grep -cP '\tunused\t' out/uk_$v.txt)"; done
(cd $N; export FABLE_ROOT=$N FABLE_REPO=$N W=$N; for n in calltargets rowdata; do python3 -I $LT/coordinator/kit/$n.py $X/ahead/kit $X/out6b --exe "$FABLE_EXE" > $X/out/$n.txt 2>&1; echo "$n rc $?"; tail -2 $X/out/$n.txt | cut -c1-250; grep -E '^(BAD|DIFFERS|NOT READ|NO OBJECT)' $X/out/$n.txt | cut -c1-250 | head; done)
python3 - <<'P'
import os,struct,re
X=os.environ['X']+'/'; O={l.split('\t')[0]:l.split('\t')[3:5] for l in open(X+'out/measure.tsv').read().split('\n') if l}; N=lambda x: re.sub(r'A0x[0-9a-f]{8}','A0x',x)
def al(p,s):
    b=open(p,'rb').read(); ns=struct.unpack_from('<H',b,2)[0]; sp,ny=struct.unpack_from('<II',b,8); st=sp+18*ny; i=0
    while i<ny:
        o=sp+18*i; q=b[o:o+8]; n=(b[st+struct.unpack('<I',q[4:])[0]:].split(b'\0',1)[0] if q[:4]==b'\0'*4 else q.rstrip(b'\0')).decode('latin1'); k=struct.unpack_from('<h',b,o+12)[0]
        if k>0 and N(n)==N(s): return 1<<(((struct.unpack_from('<I',b,20+40*(k-1)+36)[0]>>20)&15)-1)
        i+=1+b[o+17]
c=0
for a,(h,n) in O.items():
    x,y=al(X+f'obj/h/{a}.obj',h),al(X+f'obj/n/{a}.obj',n)
    if x!=y or y is None or y>1 and int(a,16)%y: c+=1; print('align',a,x,'->',y,'address mod 16',int(a,16)%16)
print('rows',len(O),'with another alignment',c)
P
(cd $T; S=$L/acc python3 $S/research/access.py $X/obj/n 2>&1 | tail -3 | cut -c1-250); echo POSTDONE
