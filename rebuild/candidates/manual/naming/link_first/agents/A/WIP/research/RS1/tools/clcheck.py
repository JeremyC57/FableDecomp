"""clcheck.py <address> ...: the edited copy of a row through the lane's cl, against the object of the unedited row: the row's own function byte for byte
with its relocations (names compared, a listed new name allowed), and each class table against retail. Appends to work/clcheck.tsv."""
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from check import *
from want import SELF
def func(ob, name):
    for nm, sec, val, scl, _ in ob.syms.values():
        if sec > 0 and L.blank(nm) == L.blank(name): 
            d = ob.data(sec); ends = sorted(s[2] for s in ob.syms.values() if s[1] == sec and s[4] and s[2] > val); e = ends[0] if ends else len(d)
            return d[val:e], [(r[0] - val, ob.syms[r[1]][0], r[2]) for r in ob.relocs(sec) if val <= r[0] < e]
def comp(o, path, out):
    fl = [f for f in flags[o].split() if f not in ('/O2', '/Oy', '/W3', '/D_USE_ANSI_CPP')]
    tool = W + '/tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py'
    r = subprocess.run(['nice', '-n', '10', 'python3', '-I', tool, path, out] + fl + ['/IZ:' + x.replace('/', '\\') for x in (HD, os.path.dirname(src(o)))], capture_output=True, text=True, env={**os.environ, 'FABLE_ROOT': W, 'C32X_TOOLSET': ''})
    return r.returncode, r.stdout + r.stderr
if __name__ == '__main__':
    B = pickle.load(open(ME + '/work/bads.pkl', 'rb')); os.makedirs(ME + '/work/cl', exist_ok=True)
    for o in sys.argv[1:]:
        rc, msg = comp(o, f'{ME}/out/{o}.cpp', f'{ME}/work/cl/{o}.obj'); me = SELF.get(int(o, 16))
        if rc: print(o, 'cl error', re.sub(r'\s+', ' ', msg)[:400]); open(ME + '/work/clcheck.tsv', 'a').write(f'{o}\tcl error\t\n'); continue
        new = L.Obj(open(f'{ME}/work/cl/{o}.obj', 'rb').read()); old = L.Obj(open(f'{LP}/obj/{o}.obj', 'rb').read())
        a, b = func(old, me), func(new, me); how = 'no function'
        if a and b:
            bd = a[0] == b[0]; rl = [x for x, y in zip(a[1], b[1]) if (x[0], x[2]) != (y[0], y[2]) or L.blank(x[1]) != L.blank(y[1]) and not re.match(r'\$[LS]|__real|\?\?_C', x[1])]
            how = 'SAME' if bd and not rl and len(a[1]) == len(b[1]) else 'bytes same, names: ' + str([(x[1], y[1]) for x, y in zip(a[1], b[1]) if L.blank(x[1]) != L.blank(y[1])][:3]) if bd else 'BYTES DIFFER %d/%d' % (len(a[0]), len(b[0]))
        T = tables(o, new); tb = []
        for t, ra, _ in B.get(o, []): tb.append(t[4:40] + ':' + ('gone' if t not in T else 'right' if not verdict(t, T[t], ra) else 'WRONG ' + str(verdict(t, T[t], ra)[:2])))
        do = {s[0] for s in old.syms.values() if s[1] > 0 and s[3] == 2}; dn = {s[0] for s in new.syms.values() if s[1] > 0 and s[3] == 2}
        extra = sorted(x for x in {L.blank(y) for y in dn} - {L.blank(y) for y in do} if not x.startswith('??_C')); lost = sorted(x for x in {L.blank(y) for y in do} - {L.blank(y) for y in dn} if not x.startswith('??_C'))
        line = [o, how, ' '.join(tb), 'new: ' + ' '.join(extra), 'gone: ' + ' '.join(lost)]; print(' | '.join(line)[:900]); open(ME + '/work/clcheck.tsv', 'a').write('\t'.join(line) + '\n')
