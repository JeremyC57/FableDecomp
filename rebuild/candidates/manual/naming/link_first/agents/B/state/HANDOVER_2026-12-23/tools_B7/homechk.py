# homechk.py KDIR.. : call lines of HAND.tsv whose new name is not the home's name (kit's new self, else self_symbols; a truncated table line counts by prefix)
import sys
B='LANEROOT/p9_b7/'; S={l.split('\t')[0]:l.split('\t')[1] for l in open(B+'wt2/rebuild/oracles/self_symbols.tsv',encoding='utf-8') if '\t' in l}
for k in sys.argv[1:]:
    Q=[l.split('\t') for l in open(B+k+'/HAND.tsv').read().split('\n')[1:] if l]; N={q[0]:q[2] for q in Q if q[0]==q[3]}; seen=set()
    for q in Q:
        if q[0]==q[3]: continue
        h=N.get(q[3]) or S.get(q[3],'(none)')
        if q[2]!=h and not (h!='(none)' and q[2].startswith(h)) and (q[3],q[2]) not in seen: seen.add((q[3],q[2])); print(k,q[0],q[3],q[2][:130],'| home',h[:130])
