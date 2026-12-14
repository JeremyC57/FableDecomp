# moves.py <base rec> <new rec> <groupdir> : status moves -> EXPECTED_MOVES.tsv (address from to self_leaf), SPELLING_MOVES.tsv, and the no-new-split verdict
import sys,json
a=json.load(open(sys.argv[1])); b=json.load(open(sys.argv[2])); G=sys.argv[3]
mv=['address\tfrom\tto\tself_leaf']; sp=['address\tstatus\tn_before\tn_after\tspellings_after']; bad=[]
RANK={'agree_pdb':0,'agree_std':0,'agree_descriptive':1,'agree_unverified':2,'rtti_identified':2,'standin':3,'catalog_standin':3,'split_fixable':4,'split_pdb_multi':5,'split_unknown':5}
for k in sorted(set(a)|set(b)):
    x=a.get(k,{}); y=b.get(k,{}); xs=x.get('status') or '-'; ys=y.get('status') or '-'
    if xs!=ys:
        mv.append(f"{k}\t{xs}\t{ys}\t{y.get('self_leaf','')}")
        if ys.startswith('split') and not xs.startswith('split'): bad.append(f'NEW_SPLIT {k} {xs} -> {ys} {y.get("spellings","")[:300]}')
        elif RANK.get(ys,9)>RANK.get(xs,9): bad.append(f'WORSE {k} {xs} -> {ys} {y.get("spellings","")[:300]}')
    elif str(x.get('n_spellings'))!=str(y.get('n_spellings')):
        sp.append(f"{k}\t{ys}\t{x.get('n_spellings')}\t{y.get('n_spellings')}\t{y.get('spellings','')}")
        if int(y.get('n_spellings') or 0)>int(x.get('n_spellings') or 0): bad.append(f'MORE_SPELLINGS {k} {ys} {x.get("n_spellings")} -> {y.get("n_spellings")} {y.get("spellings","")[:300]}')
open(G+'/EXPECTED_MOVES.tsv','w').write('\n'.join(mv)+'\n'); open(G+'/SPELLING_MOVES.tsv','w').write('\n'.join(sp)+'\n'); open(G+'/TRACKER_BAD.txt','w').write('\n'.join(bad)+('\n' if bad else ''))
print(len(mv)-1,'status moves;',len(sp)-1,'spelling-count moves;',len(bad),'bad'); print('\n'.join(bad[:30]))
