# gcheck.py <spec.tsv>...: per inline row, the call targets of our ??_G<C> (relocations in scratch/cmp_<a>.obj) vs the spellings bound at the
# call targets of retail's ??_G (vftable slot 0). Prints OK / BAD per row.
import os,sys,re,subprocess
A=os.environ['A']; EXE=os.environ['FABLE_EXE']
exec(open(A+'/tools/vtdiff.py').read().split('sv={')[0])
for sp in sys.argv[1:]:
    for l in open(sp):
        p=l.rstrip('\n').split('\t'); a,C,vtx=p[0],p[1],p[5]
        if vtx=='-': continue
        g=vt(int(vtx,16))[0]
        d=subprocess.run(['objdump','-d','-M','intel',f'--start-address=0x{g:x}',f'--stop-address=0x{g+64:x}',EXE],capture_output=True,text=True).stdout
        rt=[]
        for x in d.splitlines():
            m=re.search(r'call\s+0x([0-9a-f]+)',x)
            if m: rt.append(nm(m.group(1).zfill(8)))
            if re.search(r'\tret',x): break
        o=subprocess.run(['llvm-objdump','-dr',f'--disassemble-symbols=??_G{C}@@UAEPAXI@Z',f'{A}/scratch/cmp_{a}.obj'],capture_output=True,text=True).stdout
        ours=[x.split()[-1] for x in o.splitlines() if 'IMAGE_REL_I386_REL32' in x]
        print('OK ' if ours==rt else 'BAD',a,C[14:],'ours',ours,'retail',rt)
