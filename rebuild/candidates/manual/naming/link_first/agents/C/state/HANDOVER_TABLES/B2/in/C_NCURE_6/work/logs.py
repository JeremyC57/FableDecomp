import re,shutil
S='SCRATCH/';L=S+'lanes/CB3/';N=L+'nc6/';I=L+'in/C_NCURE_6/';G=I+'logs/'
t=[re.sub(r' \(not noticed.*','',l.split(' | not noticed')[0]) for l in open(N+'tst/ctl.log').read().split('\n') if ' size ' in l]+[l.split(' | not noticed')[0] for l in open(N+'tst/ctlf.log') if 'float' in l]
open(G+'tests_controls.txt','w').write('\n'.join(x.rstrip() for x in t)+'\n')
p=open(L+'d1/pt_C_NCURE_6.log').read()
print(set(re.sub(r'^\w{8} ','',l) for l in p.split('\n') if re.match(r'[0-9a-f]{8} ',l)))
p=p.replace('| own object needed','| does not link without the object of the row');open(G+'pretest.txt','w').write(p)
for a,b in(('retail.tsv','retail.tsv'),('co.tsv','copiesonly.tsv')):shutil.copy(N+a,G+b)
for a,b in(('uc_h.out','copies_head.txt'),('uc_n.out','copies_new.txt')):open(G+b,'w').write(''.join(l for l in open(N+a) if not l.startswith(('EQUAL','READ ALL'))))
