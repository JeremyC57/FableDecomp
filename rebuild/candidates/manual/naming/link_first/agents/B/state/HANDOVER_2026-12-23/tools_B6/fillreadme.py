"""fillreadme.py KDIR KITOUT : fills @M@ (EXPECTED_MOVES.tsv lines) and @C@ (KDIR/cens_rows.txt, rows the census was run for; the paragraph goes if none) in KDIR/README.md"""
import sys,os,re
K,O=sys.argv[1:3]; p=K+'/README.md'; t=open(p).read(); T=K+'/README.tmpl'
if '@M@' in t or not os.path.exists(T): open(T,'w').write(t)   # README.tmpl keeps the marks, so a second run fills them again
F=K+'/README.filled'
if os.path.exists(F) and '@M@' not in open(p).read() and open(p).read()!=open(F).read(): sys.exit('STOP README.md was edited after it was filled: put the edit in README.tmpl (with its marks)')
t=open(T).read()
m=len([l for l in open((K+'/trk_kit' if os.path.exists(K+'/trk_kit/EXPECTED_MOVES.tsv') else O)+'/EXPECTED_MOVES.tsv').read().splitlines()[1:] if l.strip()])
c=sorted(set(open(K+'/cens_rows.txt').read().split())) if os.path.exists(K+'/cens_rows.txt') else []
t=t.replace('@M@',str(m)); t=t.replace('@C@',' '.join('0x'+a.upper() for a in c)) if c else re.sub(r'\*\*Census\.\*\*[^\n]*@C@\.\n\n','',t)
open(p,'w').write(t); open(F,'w').write(t); print('README: moves',m,'census rows',len(c))
