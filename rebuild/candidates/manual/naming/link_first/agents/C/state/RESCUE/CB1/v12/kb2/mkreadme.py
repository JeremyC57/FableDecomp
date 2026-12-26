"""mkreadme.py: k/C_BANK_CLASS_2.README.md from readme.tpl and the three row lists; stops when a row is in two lists or the sum is not diff_all.rows"""
import os
L=os.environ['L']; X=L+'/v12/kb2/'; r=lambda f:sorted(open(X+f).read().split())
e,j,u,a=r('edited.rows'),r('join.rows'),r('joinunw.rows'),r('diff_all.rows')
assert len(set(e+j+u))==len(e+j+u) and set(e+j+u)==set(a),(len(e),len(j),len(u),len(a),sorted(set(a)^set(e+j+u))[:9])
f=lambda x:'\n'.join(' '.join('0x'+y.upper() for y in x[i:i+10]) for i in range(0,len(x),10))
t=open(X+'readme.tpl').read()
for k,v in dict(N=len(a),E=len(e),J=len(j),U=len(u),EL=f(e),JL=f(j),UL=f(u)).items(): t=t.replace('{%s}'%k,str(v))
open(L+'/k/C_BANK_CLASS_2.README.md','w').write(t); print(len(a),len(e),len(j),len(u))
