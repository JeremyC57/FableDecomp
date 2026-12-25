import sys
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/'; H={l.split('\t')[0] for l in open('rebuild/oracles/self_symbols.tsv')}
for K in sys.argv[1:]: print(K,' '.join(a for a in open(L+K+'/in.txt').read().split() if a not in H))
