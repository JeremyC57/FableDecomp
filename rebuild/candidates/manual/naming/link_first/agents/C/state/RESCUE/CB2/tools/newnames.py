"""newnames.py KIT [pre] : r/KIT/new_names.tsv (input of slotself, desccheck, sigcmt) from the row lines of r/KIT/HAND0.tsv when the file is missing (empty for a kit without a rename).
Without `pre` (after the build) every line is held against the built kit's SELF_SYMBOLS.tsv, and a line of HAND0.tsv that the file lacks is a stop too. (main, 2026-12-27)"""
import os,sys
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; sys.path.insert(0,L+'tools'); import hand0
K=sys.argv[1]; pre='pre' in sys.argv[2:]; R=L+'r/%s/'%K; p=R+'new_names.tsv'; O={a:n for a,(o,n) in hand0.own(R).items()}
if not os.path.exists(p): open(p,'w').write(''.join('%s\t%s\n'%x for x in sorted(O.items()))); print('NEWNAMES',K,'written',len(O))
F=dict(l.rstrip('\n').split('\t')[:2] for l in open(p) if '\t' in l); bad=[('HAND0',a,n,F.get(a)) for a,n in O.items() if F.get(a)!=n]
if not pre:
    s=S+'codex_review/kits/%s/SELF_SYMBOLS.tsv'%K; B=dict(l.rstrip('\n').split('\t')[:2] for l in open(s) if '\t' in l); bad+=[('BUILT',a,n,B.get(a)) for a,n in F.items() if B.get(a)!=n]
print('NEWNAMES STOP' if bad else 'NEWNAMES',K,'lines',len(F),*(bad or ['OK'])); sys.exit(bool(bad))
