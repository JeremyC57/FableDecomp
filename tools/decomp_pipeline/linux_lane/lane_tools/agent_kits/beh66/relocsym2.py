# relocsym2.py <batchdir> <lvwdir>: per row object, the relocation-target symbols vs spec column 5 (';'-joined, '-' = none; empty = the
# tailjmp default {operator new, ??0<C>@@QAE@XZ}), and the defined external symbols, which must be exactly the leaf plus, where present,
# anonymous-namespace helpers (?...@?A0x...) and string literals (??_C@); every other defined symbol (a COMDAT copy) is flagged.
import sys,glob,subprocess
B,L=sys.argv[1:3]; bad=0
for l in open(B+'/spec.tsv'):
    if not l.strip() or l.startswith('#'): continue
    p=l.rstrip('\n').split('\t'); a,c,leaf=p[0],p[1],p[3]
    col=p[4] if len(p)>4 else ''
    exp=set() if col=='-' else (set(col.split(';')) if col else {'??2@YAPAXI@Z',f'??0{c}@@QAE@XZ'})
    f=glob.glob(f'{L}/*/*/{a}/{a}.obj')
    if not f: print('RELOCSYM',a,'no object'); bad+=1; continue
    nm=subprocess.run(['llvm-nm','--defined-only',f[0]],capture_output=True,text=True).stdout
    defs={x.split()[-1] for x in nm.splitlines() if x.strip() and x.split()[-2] in 'TtDdRrBb'}
    roots=[leaf]+sorted(d for d in defs if '@?A0x' in d)
    got=set()
    for s in roots:   # relocations inside the leaf and the scaffolding helpers only (unreferenced COMDAT copies are pk's business)
        r=subprocess.run(['llvm-objdump','-dr','--disassemble-symbols='+s,f[0]],capture_output=True,text=True).stdout
        got|={x.split()[-1] for x in r.splitlines() if 'IMAGE_REL_I386' in x.upper() or 'DISP32' in x.upper() or 'DIR32' in x.upper()}
    extra=sorted(d for d in defs if d!=leaf and '@?A0x' not in d and not d.startswith('??_C@'))
    ok=(got==exp and leaf in defs)
    print('RELOCSYM',a,'OK' if ok else 'BAD','relocs',sorted(got),'' if got==exp else f'want {sorted(exp)}','unreferenced_copies',len(extra),'' if leaf in defs else 'LEAF_NOT_DEFINED')
    bad+=not ok
print('RELOCSYM_CHECK','OK' if not bad else f'{bad} BAD')
