import json, sys
ev = json.load(open(sys.argv[1])); want = sys.argv[2]
pend = []; groups = []
for e in ev:
    if e[0] == 'd': pend.append(e[1])
    elif e[0] == 'pipe': groups.append((e[1], pend)); pend = []
    elif e[0] == 'err': print('ERR', e[1][-300:])
for name, ds in groups:
    if name and want in name:
        print(name, len(ds), 'decisions')
        for i, d in enumerate(ds):
            print(f"{i:3d} {d.get('p')} r={d.get('r')} sz={d.get('sz','-')!s:>4} sh={d.get('sh','-')!s:>5} cap={d.get('cap','-')} {d['n'][:120]}")
