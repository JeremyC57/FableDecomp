"""exe286.py: folder out/a for exe.py and retail.sh: sources, objects, names of all rows (64 and those that join)"""
import shutil,glob,os,re
L='SCRATCH/lanes/CD2/'; N=L+'n3/'; A=N+'out/a/'; own=open(N+'rows.txt').read().split(); J=open(N+'joined.txt').read().split(); open(A+'rows.txt','w').write('\n'.join(own+J)+'\n')
for r in own: shutil.copy(N+f'src/{r}.cpp',A+'src/'); os.symlink(N+f'obj/n/{r}.obj',A+f'obj/{r}.obj')
for r in J:
    f=N+f'jsrc/{r}.cpp'; g2=L+f'n2/src/{r}.cpp'; f=f if os.path.exists(f) else g2 if os.path.exists(g2) else glob.glob(L+f'tree/rebuild/src/compiled/{r[:2]}/{r[2:4]}/*_{r}.cpp')[0]; shutil.copy(f,A+f'src/{r}.cpp'); os.symlink(N+f'joinobj/{r}.new.obj',A+f'obj/{r}.obj')
nm=dict(l.rstrip('\n').split('\t')[:2] for l in open(N+'names.tsv')); n2=dict(l.rstrip('\n').split('\t')[:2] for l in open(L+'n2/names.tsv')); s={r:f'{r}\t{x}\tRELOCATION_MATCH\t{x}' for r,x in {**n2,**nm}.items()}; nn=set(); hs={l.split('\t')[0]:l.split('\t')[1] for l in open(L+'tree/rebuild/oracles/self_symbols.tsv',errors='replace') if '\t' in l}
for k in('C_NSOUND_2','C_NSOUND_3'):
    for l in open(L+f'in/{k}/HAND.tsv').read().split('\n')[1:]:
        q=l.split('\t')
        if len(q)==4: nn.add(f'{q[2]}\t{q[3]}')
for r in J:
    if r[:2]!='01': continue
    m=re.search(r'parent @ 0x([0-9A-F]{8})',open(A+f'src/{r}.cpp',errors='replace').read()); p=m and m[1].lower(); x=nm.get(p) or n2.get(p) or hs.get(p) or (re.findall(r'^// Leaf:\s*(\?\S+)',open(A+f'src/{r}.cpp',errors='replace').read(),re.M) or [None])[0]
    if x: s[r]=f'{r}\t{x}\tRELOCATION_MATCH\tUnwind@{r}'
for l in open(L+'in/C_NSOUND_3/SELF_ADD.tsv'): q=l.rstrip('\n').split('\t'); assert s[q[0]]==l.rstrip('\n'),l
open(A+'SELF.tsv','w').write('\n'.join(sorted(s.values()))+'\n'); open(A+'NAMES.tsv','w').write('\n'.join(sorted(nn))+'\n'); print(len(own)+len(J),'rows',len(s),'self lines',len(nn),'names')
