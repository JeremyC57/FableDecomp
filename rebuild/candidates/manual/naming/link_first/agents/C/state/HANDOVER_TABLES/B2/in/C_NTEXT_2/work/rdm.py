"""rdm.py: README of C_NTEXT_2 with the tokens that are known before the build -> readme_ntext2_v.md; after the build it copies the lists and logs into the kit (fin.sh calls it)"""
import os,re,shutil
L='SCRATCH/lanes/CD2/';B=L+'nt2/'; s=open(L+'readme_ntext2.md').read(); R=open(B+'rows.txt').read().split()
n=len(open(B+'MODEL_TESTS.tsv').read().rstrip('\n').split('\n'))-1; own=len(open(B+'own.lst').read().split()); assert f'{len(R)} changed rows' in s and f'**Tests: {own} rows have new tests' in s and own+n==len(R)
q=open(B+'logs/readers.log').read(); m=re.search(r'rows checked (\d+)',q); d=re.search(r'rows that differ: *([0-9a-f ]*)',q)[1].split(); assert 'READERSDONE' in q
P=[l.split() for l in open(B+'logs/readers_file.log')]; assert sorted(x[0] for x in P)==sorted(d) and all(x[-1]=='0' for x in P),(d,P)   # the preprocessed texts without the name of the folder
assert s.count('READERLINE')==1; s=s.replace('READERLINE',f'With the switches off the text is the same as before for all {int(m[1]):,} landed rows that read one of them (`logs/readers.log`); { {6:"six",8:"eight"}.get(len(d),len(d)) } rows differ only in the path that `__FILE__` holds ('+', '.join('0x'+x.upper() for x in d)+').')
c=[l for l in open(B+'ctl.log') if re.match(r'^[0-9a-f]{8} errors',l)]; e=sum(int(l.split()[2]) for l in c); g=sum(int(l.split()[4]) for l in c); print('controls',len(c),'rows',e,'errors',g,'noticed')
assert (e,g)==(785,768),'numbers of the controls in the README'
open(L+'readme_ntext2_v.md','w').write(s)
for d in(L+'../../codex_review/kits/C_NTEXT_2/',L+'b/C_NTEXT_2/'):
    if os.path.isdir(d):
        shutil.copy(B+'MODEL_TESTS.tsv',d+'MODEL_TESTS.tsv'); os.makedirs(d+'logs',exist_ok=True)
        for a,b in(('ctl.log','ctl.log'),('controls.txt','controls.txt'),('out/pdbraw.tsv','pdbraw.tsv'),('out/ld_head.txt','ld_head.txt'),('out/ld_src.txt','ld_src.txt'),('logs/readers.log','readers.log'),('logs/readers_file.log','readers_file.log'),('logs/ctl_all3.log','ctl_all3.log'),('retail.tsv','retail.tsv'),('logs/chkall.log','chkall.log')): shutil.copy(B+a,d+'logs/'+b)
print('rows',len(R),'model tests',n,'tokens left',sorted(set(re.findall(r'\b[A-Z]{5,}\b',re.sub(r'`[^`]*`','',s)))))
