#!/usr/bin/env python3
"""lay515.py <b> <addr> <head_class> <new_class> (NF515: lay514 with a separate class name per side; the record match is on the
class text clang prints, e.g. `CCountedPointer<NPlayerGui::CDrawStamina>`)...: R484-1 for a switch-route row whose self's class changes (free / made-up derived view -> the header
class): clang MS-ABI record layout of <class> in the HEAD source (batches/<b>/orig/rows/<a>.cpp) v the new one (batches/<b>/rows/<a>.cpp).
Prints sizeof both sides, vfptr presence, and every named field present on both sides with its offset (MOVED when it differs).
Writes batches/<b>/evidence/layout/lay514_<a>.txt."""
import sys, os, re, subprocess
S = os.environ['S']; R = '/home/user/FableDecomp'; W = S + '/w22/agentNF526'
CL = ['clang++', '-target', 'i686-pc-windows-msvc', '-fms-extensions', '-fms-compatibility', '-fms-compatibility-version=13.10', '-fsyntax-only',
      '-w', '-Xclang', '-fno-wchar', '-I' + R + '/rebuild/include', '-isystem', S + '/wine/vc71/include', '-Xclang', '-fdump-record-layouts']
b, a, hcls, ncls = sys.argv[1], sys.argv[2], sys.argv[3], sys.argv[4]
B = W + '/batches/' + b; od = B + '/evidence/layout'; os.makedirs(od, exist_ok=True)
def dump(src, tag, cls):
    t = open(src, encoding='utf-8').read() + '\ntypedef char lay514_probe[sizeof(%s)];\n' % cls
    p = '%s/_l515_%s_%s.cpp' % (od, a, tag); open(p, 'w').write(t)
    r = subprocess.run(CL + [p], capture_output=True, text=True, timeout=300); os.replace(p, p + '.txt')
    for blk in r.stdout.split('*** Dumping AST Record Layout')[1:]:
        lines = blk.strip().splitlines()
        nz = lambda s: re.sub(r'\b(class|struct)\s+', '', s).replace(' ', '')
        if lines and nz(lines[0].split('|', 1)[-1]) == nz(cls):
            f = {}; vf = False; size = None
            for l in lines[1:]:
                m = re.match(r'\s*(\d+)\s*\|\s{3}(\S.*\S)\s*$', l)   # direct members only (3 spaces of nesting)
                if m:
                    nm = m.group(2).split()[-1]
                    if 'vftable pointer' not in m.group(2) and '(primary base)' not in m.group(2) and '(base)' not in m.group(2): f[nm] = int(m.group(1))
                if 'vftable pointer' in l: vf = True
                m = re.search(r'sizeof=(\d+)', l)
                if m: size = int(m.group(1))
            return size, vf, f, ''
    return None, None, {}, (r.stderr.strip().splitlines() or [''])[0][:200]
hs, hv, hf, he = dump(B + '/orig/rows/%s.cpp' % a, 'H', hcls); ns, nv, nf_, ne = dump(B + '/rows/%s.cpp' % a, 'N', ncls)
common = sorted(set(hf) & set(nf_), key=lambda k: hf[k]); moved = [k for k in common if hf[k] != nf_[k]]
out = ['%s %s: HEAD sizeof %s vfptr %s fields %d %s| new sizeof %s vfptr %s fields %d %s' % (a, hcls + ' -> ' + ncls, hs, hv, len(hf), he, ns, nv, len(nf_), ne),
       'common named fields %d, moved %d: %s' % (len(common), len(moved), ' '.join(moved))]
out += ['  %-28s %4s -> %4s' % (k, hf[k], nf_[k]) for k in common]
open('%s/lay515_%s.txt' % (od, a), 'w').write('\n'.join(out) + '\n'); print('\n'.join(out[:2]))
