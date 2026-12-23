"""gate6.py [out.pkl]: land_check step 6 (vtgate2 + vtbetter, the lane's own files, read from the snapshot W) for every patched row, with the 124 names landed (VTG_EXTRA). vtgate2's set-up is
loaded once; one fork per object. Verdicts: OK, BETTER (vtbetter passes), or the STOP lines. Objects: work/cl (new), lanes/LK2/lp4/obj (unedited)."""
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from base import *; import pickle, subprocess, io, contextlib
CO = W + '/tools/decomp_pipeline/linux_lane/lane_tools/coordinator'; V = ME + '/work/vt'; os.makedirs(V, exist_ok=True)
if __name__ == '__main__':
    ex = ME + '/work/names_extra.tsv'; open(ex, 'w').write(''.join(f"{r['retail_address']}\t{r['new']}\n" for r in rd('EDITS.tsv') if r['method'] == 'auto_respell'))
    os.environ.update(W=W, VTG_EXTRA=ex, VTG_HEAD_BINDINGS=W + '/rebuild/oracles/reloc_bindings.tsv'); src_ = open(CO + '/vtgate2.py').read(); i = src_.index('\nbad=0\nfor o in sys.argv[1:]:')
    old = sys.argv; sys.argv = ['vtgate2.py']; sys.path.insert(0, CO); g = {'__name__': 'vtgate2', '__file__': CO + '/vtgate2.py'}; exec(compile(src_[:i], 'vtgate2.py', 'exec'), g); run = compile(src_[i:], 'vtgate2.py', 'exec')
    sys.stdout = sys.__stdout__
    def gate(obj, out):
        if os.path.exists(out) and os.path.getsize(out) and open(out).read().rstrip().endswith(('GATE2 OK', 'GATE2 BAD')): return   # done in an earlier run (delete work/vt to start again)
        sys.stdout.flush(); p = os.fork()
        if not p:
            f = open(out, 'w')
            with contextlib.redirect_stdout(f):
                g['sys'].argv = ['vtgate2.py', obj]
                try: exec(run, g)
                except BaseException as e: print('CRASH', repr(e))
            f.close(); os._exit(0)
        os.waitpid(p, 0)
    use = old[2:] or pickle.load(open(ME + '/work/pack.pkl', 'rb'))[0]; R = {}; GONE = {l.split('\t')[0] for l in open(ME + '/VT_GONE.tsv')}
    vg = ME + '/VT_GONE.tsv'; os.path.exists(vg) and [gate(f'{S}/lanes/LK2/lp4/obj/{e}.obj', f'{V}/vt_{e}.txt') for e in {l.split('\t')[2] for l in open(vg)} if re.fullmatch('[0-9a-f]{8}', e)]
    for o in use:
        n = f'{ME}/work/cl/{o}.obj'; h = f'{S}/lanes/LK2/lp4/obj/{o}.obj'
        if not os.path.exists(n): continue
        gate(n, f'{V}/n_{o}.txt'); t = open(f'{V}/n_{o}.txt').read().rstrip().split('\n')[-1]
        if t == 'GATE2 OK' and o not in GONE: R[o] = ('OK', 0, []); continue      # no table left the object (prove.py's `not emitted` list), and all of them are right
        gate(h, f'{V}/h_{o}.txt')
        one = ME + '/work/vg1.tsv'; open(one, 'w').write(''.join(l for l in (open(vg) if os.path.exists(vg) else ()) if l.startswith(o)))
        b = subprocess.run(['python3', CO + '/vtbetter.py', o, f'{V}/h_{o}.txt', f'{V}/n_{o}.txt', one, V], capture_output=True, text=True)
        R[o] = ('OK' if t == 'GATE2 OK' else t, b.returncode, [l.strip() for l in (b.stdout + b.stderr).split('\n') if 'STOP' in l or 'Error' in l])
    pickle.dump(R, open(ME + '/work/gate6.pkl' if not old[2:] else ME + '/work/gate6_part.pkl', 'wb'))
    c = collections.Counter((v[0], 'better' if not v[1] else 'stop') for v in R.values()); print(c, len(R))
