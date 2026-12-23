"""newlocal.py: for every text of tmp/done: the class models that the row did not have before (header rule: such a row is `hand`). Writes tmp/NEWLOCAL.tsv."""
import glob, os, re, sys, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import rowmodel as RM, fix_row as F
def names(t): return {F.standins(t)[1].get(c.name, c.name).split('::')[-1] for c in RM.classes(t)}
def new(a, t):
    h = open(glob.glob(f'{F.W}/rebuild/src/compiled/{a[:2]}/{a[2:4]}/*_{a}.cpp')[0], encoding='utf-8', errors='replace', newline='').read().replace('\r\n', '\n')
    return sorted(names(t) - names(h) - {k.split('::')[-1] for k in re.findall(r'\b(?:class|struct)\s+(\w+)[^;{]*\{', RM.blank(h))})
if __name__ == '__main__':
    R = os.environ['S'] + '/research/C5/tmp/'; c = collections.Counter(); o = open(R + 'NEWLOCAL.tsv', 'w'); n = 0
    for f in sorted(glob.glob(R + 'done/*.cpp')):
        x = new(os.path.basename(f)[:-4], open(f).read()); c.update(x); n += bool(x); o.write(os.path.basename(f)[:-4] + '\t' + ' '.join(x) + '\n')
    print(n, 'of', len(glob.glob(R + 'done/*.cpp')), c.most_common(30))
