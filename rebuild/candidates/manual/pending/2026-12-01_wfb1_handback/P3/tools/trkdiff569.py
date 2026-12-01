import json, sys, collections
a = json.load(open(sys.argv[1])); b = json.load(open(sys.argv[2]))
def st(x, k): r = x.get(k) or {}; return r.get('status'), r.get('n_spellings')
ch = collections.Counter()
for k in sorted(set(a) | set(b)):
    if st(a, k) != st(b, k) or (a.get(k) or {}).get('spellings') != (b.get(k) or {}).get('spellings'):
        ch[(st(a,k)[0], st(b,k)[0])] += 1
        print(k, st(a, k), '->', st(b, k), '|', (b.get(k) or {}).get('spellings', '')[:300])
print('SUMMARY', dict(ch))
