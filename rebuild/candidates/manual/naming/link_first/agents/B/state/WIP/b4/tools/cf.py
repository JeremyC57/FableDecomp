# order census/addrs.txt: rows whose source names an old symbol of the kits first
import re,glob
B='/opt/fable_lane/p9_b4/'; A=open(B+'census/addrs.txt').read().split()
old=set()
for k in('k_d1','k_ds','k_sa','k_te','k_ti','k_vc','k_dv','k_d4'):
    try:
        for l in open(B+k+'/HAND.tsv').read().splitlines()[1:]: old.add(l.split('\t')[1])
        for l in open(B+k+'/out/SELF_SYMBOLS.tsv').read().splitlines()[1:]: old|={x for x in l.split('\t') if '@' in x}
    except FileNotFoundError: pass
    try: old|={l.split('\t')[1] for l in open(B+k+'/own.tsv').read().splitlines() if l.split('\t')[1]!=l.split('\t')[2] and len(l.split('\t')[1])>5}
    except FileNotFoundError: pass
old|={'?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z','Decrement@CRetailTreeIterator','Increment@CRetailTreeIterator'}
import os
F={f[-12:-4]:f for f in glob.glob(B+'w2/rebuild/src/compiled/*/*/*.cpp')}
own=set(); [own.update(open(B+'k10/rows_%s.txt'%k).read().split()) for k in("d1","ds",'sa','te','ti','vc','dv','d4')]
hit=[a for a in A if a in own or any(o in open(F[a],encoding='utf-8',errors='replace').read() for o in old)] if all(a in F for a in A) else A
open(B+'census/addrs.txt','w').write('\n'.join(hit+[a for a in A if a not in set(hit)])+'\n'); print(len(hit),'first of',len(A))
