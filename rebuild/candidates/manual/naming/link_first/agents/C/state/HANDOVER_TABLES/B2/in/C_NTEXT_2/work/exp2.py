"""exp2.py: the moves of C_NTEXT_2 from the trial pre-check of 29 December (lanes/ahead/final), first column as measured there (differences to the committed NAMES.tsv are printed); 006aeb60 is back: its caller 0094c900 joined"""
L='SCRATCH/lanes/'
ST={l.split('\t')[0]:l.split('\t')[3] for l in open(L+'CD2/tree/rebuild/candidates/manual/naming/status/NAMES.tsv')}
M={l.split('\t')[0]:l.rstrip('\n').split('\t')[1:3] for l in open(L+'ahead/final/C_NTEXT_2/EXPECTED_ADD.tsv') if l[:2]=='00'}; M['006aeb60']=['split_fixable','agree_pdb']; out=[]
for a in sorted(M):
    f,t=M[a]; h=ST.get(a,'-')
    if h!=f: print('first column',a,f,'->',h,'to',t,'(no move, dropped)' if h==t else '')
    out.append(f'{a}\t{f}\t{t}\n')
open(L+'CD2/nt2/expected.tsv','w').write('address\tfrom\tto\n'+''.join(out)); print('written',len(out))
