import os,csv
S=os.environ['S']; K=os.environ['KEEP']+'/THIN_1/'; H=dict(l.split() for l in open(K+'homes.txt')); rows=open(K+'rows.txt').read().split(); SELF={'0121f5c0':'_$E4','0122a010':'_$E5'}
w=open(K+'E1_THIN_1.tsv','w'); w.write('address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags\n')
for a,s in SELF.items(): w.write('\t'.join((a,'ED1','self','self','hand_port',s,a,''))+'\n')
open(K+'MODEL.tsv','w').write('row\twhy\n'+''.join('%s\t%s\n'%(a,'thin row of 0x%s: one definition of the shared variable'%H[a].upper() if a in H else 'full leaf line (home of a thin row)') for a in rows if a not in SELF))
open(K+'CATALOG_EDITS.tsv','w').write('address\tfield\told\tnew\n00b7c510\tCompilerFlags\t-\t/O2 /Oy /W3 /d2inlT128\n00c96800\tCompilerFlags\t-\t/O2 /Oy /W3 /Gr\n')
