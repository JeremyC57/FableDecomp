import subprocess,sys,csv,re,collections
S='/tmp/claude-0/s/912842151751/scratchpad'
A='008fe862 00901658 00901867 009030cb 0090310e 009031ba 00902907 00902d2f 00902d03 008ffd3a 008fd38f 008fee89 008ff5d6 008ffbee 008ffcf0 00900129 008fe094 008fe394 009016b6 0090332e 00903383 00902eef 00902f49 00901750 009017f2 0095aa00'.split()
n=collections.defaultdict(list)
for l in open('rebuild/oracles/self_symbols.tsv',errors='replace'):
    for a in A:
        if a in l.lower(): n[a].append(l.strip()[:170])
for a in A: print(a,n[a][:2])
