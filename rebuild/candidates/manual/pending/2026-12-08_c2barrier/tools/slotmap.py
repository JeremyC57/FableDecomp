"""slotmap.py <retail.dis> <ours.dis> : when two listings are equal with [esp+N] masked, print the retail slot -> our slot map
   (per esp-relative displacement, with counts), i.e. the frame-packer difference."""
import sys, re, collections
a = [l for l in open(sys.argv[1]) if l.strip()]; b = [l for l in open(sys.argv[2]) if l.strip()]
pad = lambda l: bool(re.search(r'  (lea (e..), \[\2\]|lea esp, \[esp\]|mov edi, edi|nop)\s*$', l))
a = [l for l in a if not pad(l)]; b = [l for l in b if not pad(l)]
m = collections.Counter()
if len(a) != len(b): print("line counts differ", len(a), len(b))
for x, y in zip(a, b):
    rx = re.findall(r'esp \+ (0x[0-9a-f]+)\]', x); ry = re.findall(r'esp \+ (0x[0-9a-f]+)\]', y)
    if len(rx) == len(ry):
        for p, q in zip(rx, ry): m[(int(p, 16), int(q, 16), x.split()[0])] += 1
# depth-insensitive: report by address of first use
agg = collections.defaultdict(list)
for (p, q, ad), n in m.items(): agg[(p, q)].append(ad)
for (p, q), ads in sorted(agg.items()):
    print(f"retail esp+{p:#05x}  ours esp+{q:#05x}  {'same' if p == q else 'DIFF %+d' % (q - p)}  uses {len(ads)}  first {min(ads)}")
