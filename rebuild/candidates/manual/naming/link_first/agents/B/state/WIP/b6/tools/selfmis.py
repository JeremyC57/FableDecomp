"""selfmis.py KDIR... : binder lines of KIT.tsv whose target has another self at HEAD (wt3 tables) that the kit does not respell, and self lines whose other HEAD binders keep another spelling"""
import sys,re
R='/opt/fable_lane/p9_b6/wt3/rebuild/oracles/'; N=lambda s:re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)
S={l.split('\t')[0]:l.split('\t')[1] for l in open(R+'self_symbols.tsv',encoding='utf-8') if '\t' in l}
B=[l.rstrip('\n').split('\t') for l in open(R+'reloc_bindings.tsv',encoding='utf-8')]
for K in sys.argv[1:]:
    L=[l.rstrip('\n').split('\t') for l in open(K+'/KIT.tsv')][1:]; T={q[0]:N(q[5]) for q in L if q[2]=='self'}; done={(q[0],o) for q in L if q[2]=='binder' for o in q[6].split(',')}
    for q in L:
        if q[2]=='binder' and N(T.get(q[0],S.get(q[0],'?')))!=N(q[5]): print(K,'BINDER',q[0],'by',q[6],'self',S.get(q[0],'?')[:90],'!=',q[5][:120])
    for b in B:
        if len(b)>2 and b[1] in T and N(b[0])!=T[b[1]]:
            r=[o for o in re.split('[ ,;]+',b[2]) if o and (b[1],o) not in done]
            if r: print(K,'OTHER',b[1],'bound as',b[0][:100],'by',','.join(r)[:100])
