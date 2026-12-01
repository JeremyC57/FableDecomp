import sys, os, glob, shutil, re
L = sys.argv[1]
pull = dict(x.split(':') for x in sys.argv[2].split(','))
HEX = re.compile(r'^(0x)?[0-9a-fA-F]{8}$')
log = []
for run, a in pull.items():
    R = f'{L}/{run}'
    os.makedirs(f'{R}/pulled', exist_ok=True)
    for f in sorted(glob.glob(f'{R}/*.tsv') + [f'{R}/rows.txt']):
        b = os.path.basename(f)
        lines = open(f).read().split('\n')
        has_header = bool(lines and lines[0] and not HEX.match(lines[0].split('\t')[0]))
        keep = []
        for i, l in enumerate(lines):
            if has_header and i == 0:
                keep.append(l); continue
            c = l.split('\t')
            hit = c[0].lower().replace('0x', '') == a
            if b in ('TABLE_CHANGES.tsv', 'HAND_TABLE_CHANGES.tsv') and len(c) > 3 and (c[3].lower() == a or f'unit {a}' in l.lower()):
                hit = True
            if hit:
                log.append(f'{run}/{b}: dropped {l[:120]}')
                open(f'{R}/pulled/{b}', 'a').write(l + '\n')
            else:
                keep.append(l)
        open(f, 'w').write('\n'.join(keep))
    for sub in ('rows', 'orig', 'tests'):
        for p in glob.glob(f'{R}/{sub}/{a}*'):
            os.makedirs(f'{R}/pulled/{sub}', exist_ok=True)
            shutil.move(p, f'{R}/pulled/{sub}/')
            log.append(f'{run}: moved {sub}/{os.path.basename(p)}')
drop = set(sys.argv[3].split(','))
src = f'{L}/handback/EXPECTED_MOVES.tsv'
out = ['address\tfrom\tto']
for l in open(src).read().splitlines()[1:]:
    c = l.split('\t')
    if len(c) < 3 or c[1] == c[2] or c[0] in drop: continue
    out.append('\t'.join(c[:3]))
open(f'{L}/EXPECTED_MOVES.tsv', 'w').write('\n'.join(out) + '\n')
log.append(f'EXPECTED_MOVES: {len(out) - 1} moves')
print('\n'.join(log))
