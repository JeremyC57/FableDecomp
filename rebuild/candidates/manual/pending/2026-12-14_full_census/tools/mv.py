# mv.py <before.json> <after.json> <out.tsv> : tracker status moves (address from to self_leaf), plus a summary on stdout
import sys, json, collections
a = json.load(open(sys.argv[1])); b = json.load(open(sys.argv[2]))
mv = ['address\tfrom\tto\tself_leaf']; c = collections.Counter(); sp = 0
for k in sorted(set(a) | set(b)):
    x = a.get(k, {}); y = b.get(k, {}); xs = x.get('status') or '-'; ys = y.get('status') or '-'
    if xs != ys: mv.append(f"{k}\t{xs}\t{ys}\t{y.get('self_leaf', '')}"); c[(xs, ys)] += 1
    elif str(x.get('n_spellings')) != str(y.get('n_spellings')): sp += 1
open(sys.argv[3], 'w').write('\n'.join(mv) + '\n')
print(len(mv) - 1, 'status moves;', sp, 'addresses change spelling count only')
for (f, t), n in c.most_common(): print(f'  {n}\t{f} -> {t}')
