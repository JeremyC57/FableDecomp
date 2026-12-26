# bcfix.py: counts of k/C_BANK_CLASS_1.README.md after readme_tabs.py, and kitfiles/PART_JOINED.tsv
import os,re
L=os.environ['L']; K='C_BANK_CLASS_1'; p=L+'/k/%s.README.md'%K
rd=lambda f: {l.strip() for l in open(f) if l.strip()}
pt=rd(L+'/pm/pt_%s.lst'%K); pat=set(re.findall(r'(?m)^diff --git a/rebuild/src/\S*_([0-9a-f]{8})\.cpp ',open(L+'/k/%s.patch'%K,encoding='latin-1').read()))
par=rd(L+'/k/%s/kitfiles/PART_RENAME.tsv'%K)|rd(L+'/k/%s/kitfiles/PART_LIST.tsv'%K)
J=sorted(pt-par-{'00c135e0'}); X=sorted((pt&par)-pat); E=[a for a in pat if a[:2]=='00']; U=[a for a in pat if a[:2]=='01']
assert not pat-pt and len(E)+len(U)+len(X)+len(J)+1==len(pt),(len(E),len(U),len(X),len(J),len(pt))
open(L+'/k/%s/kitfiles/PART_JOINED.tsv'%K,'w').write('address\n'+''.join(a+'\n' for a in sorted(J+['00c135e0'])))
t=open(p).read(); x=lambda s:' '.join('0x'+a.upper() for a in s)
t,n=re.subn(r'%d are edited\. \d+ are unwind rows'%len(E),'%d are edited. %d are unwind rows'%(len(E),len(U)),t); assert n==1
t=t.replace('@@THINJOIN@@','''The other %d are not edited:

- %d unwind rows include an edited file as well, and none of their words changes: %s.
- 0x00C135E0 is a thin row of 0x00C12140, which is edited.
- %d rows read libpk/CSoundSystemOwner.h or libpk/PKCBinaryDataWriterStream.h, whose text changes; their own code is the same. Their list is in "Headers" below and, with 0x00C135E0, in PART_JOINED.tsv.'''%(len(X)+len(J)+1,len(X),x(X),len(J)))
open(p,'w').write(t); print(len(E),len(U),len(X),len(J))
