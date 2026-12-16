import sys,os
S=os.environ['S']; b=sys.argv[1]
mp=[l.rstrip('\n').split('\t') for l in open(f'{S}/p4b/stl4/obj/{b}.map')][1:]
for l in open(S+'/p4b/r7/R7_VARIANTS.tsv'):
    x=l.rstrip('\n').split('\t')
    if b in x[7].split(','):
        can=x[2]; ok=[p for p in mp if p[1]==can]
        print('R7',x[0],'canonical reached' if ok else 'CANONICAL NOT IN MAP', '| other pairs:',len(mp)-len(ok))
