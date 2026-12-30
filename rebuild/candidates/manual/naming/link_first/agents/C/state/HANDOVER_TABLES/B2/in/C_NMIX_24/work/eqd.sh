# eqd.sh : gate steps 7c / 7d on the trial objects (swarm/eqdry.py unchanged); reads /home/user/FableDecomp's tools
source SCRATCH/lanes/CD2/nm24/env.sh; cd $X; mkdir -p tmp eqo/h eqo/n; rm -rf eqo; mkdir -p eqo/h/obj eqo/n/obj; cp obj/h/*.obj eqo/h/obj/; cp obj/n/*.obj eqo/n/obj/
python3 - <<'P'
import os,re,pickle
X=os.environ['X']+'/'; P=pickle.load(open(X+'ahead/P.pkl','rb'))[0]; I=os.environ['I']+'/'; rows=open(X+'out/rowsall.txt').read().split()
own={}
for l in open(X+'ahead/kit/OWNERS.tsv').read().split('\n')[1:]:
    q=l.split('\t'); 
    if len(q)>1: own[q[0]]=q[1]
open(X+'eqo/n/NAMES.tsv','w').write(''.join('%s\t%s\n'%(a,own[a]) for a in rows if a in own)); open(X+'eqo/h/NAMES.tsv','w').write(''.join('%s\t%s\n'%(a,P[a+'#self']) for a in rows if P.get(a+'#self')))
print('names',len(own),'missing',[a for a in rows if a not in own])
P
rm -rf tmp/in; cp -r $I tmp/in; cp out/rowsall.txt tmp/in/rows.txt; for a in $(cat out/rowsall.txt); do [ -f tmp/in/src/$a.cpp ] || cp out/hsrc/$a.cpp tmp/in/src/; done; [ -f tmp/in/MODEL_TESTS.tsv ] || printf 'address\ttest\twhy\n' > tmp/in/MODEL_TESTS.tsv
EQTMP=$X/tmp python3 $S/swarm/eqdry.py $X/tmp/in $X/eqo/h/obj $X/eqo/n/obj > out/eqdry.txt 2>&1; tail -1 out/eqdry.txt; grep -v ^NOTE out/eqdry.txt | cut -c1-420; grep -c ^NOTE out/eqdry.txt; rm -rf eqo tmp/in
