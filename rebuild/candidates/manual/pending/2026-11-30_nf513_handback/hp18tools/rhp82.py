#!/usr/bin/env python3
"""rhp82.py <inc_tree> <out.tsv>: the RHP8-2 owed control, per HP8 "Contract default" header H.
Block: its gate (`#if defined(<branch>)`, or none for the 7 unconditional chunk / manager blocks), the macros M it defines and its
prerequisite #includes. The configured prerequisites P of H: every header H includes after the block whose text tests one of M.
One TU per (H, P): the gate macros (so the block is live), `#include P` first WITHOUT M, then `#include H`; clang -fsyntax-only.
  ERROR_FIRES  the TU stops (P's model without M and H's needs disagree, and the compiler says so): the block does not hide it;
  COMPILES     it compiles: the block silently defined M after P was configured without it, so the block gains
               `&& !defined(<P's guard>)` (RHP8-2);
  NO_PREREQ    H includes no header that tests M.
Lane env (S), python3 -I -B. Writes only <out.tsv> and work/rhp82/*.cpp."""
import sys, os, re, subprocess
inc, outp = sys.argv[1:3]; S = os.environ['S']; W = S + '/w22/agentNF513/work/rhp82'; os.makedirs(W, exist_ok=True)
def syn(src, tag):
    p = f'{W}/{tag}.cpp'; open(p, 'w').write(src)
    r = subprocess.run(['clang', '-x', 'c++', '--target=i686-pc-windows-msvc', '-fms-extensions', '-fms-compatibility', '-fms-compatibility-version=13.10',
                        '-w', '-Xclang', '-fno-wchar', '-I' + inc, '-isystem', S + '/wine/vc71/include', '-fsyntax-only', p], capture_output=True, text=True, errors='replace')
    return [re.sub(r'^.*?/inc_\w+/', '', l) for l in r.stderr.split('\n') if ' error: ' in l]
def guard(path):
    for l in open(path, encoding='utf-8', errors='replace'):
        m = re.match(r'\s*#\s*ifndef\s+(FABLE_ENGINE_\w+|\w+_H\w*)\s*$', l)
        if m: return m.group(1)
    return '-'
o = open(outp, 'w'); o.write('header\tgate\tmacros\tprereq\tprereq_guard\tverdict\tfirst_error\n')
for dp, dn, fn in os.walk(inc + '/engine'):
    for f in sorted(fn):
        p = os.path.join(dp, f); rel = os.path.relpath(p, inc); L = open(p, encoding='utf-8', errors='replace').read().split('\n')
        if not any(('Contract default (HP8' in l or 'Contract default (HP9' in l) for l in L[:6]): continue
        g = next((k for k, l in enumerate(L) if re.match(r'\s*#\s*ifndef\s+FABLE_ENGINE_', l)), None)
        blk = L[:g]; gate = [x for l in blk if l.startswith('#if defined(') for x in re.findall(r'defined\((\w+)\)', l)]
        M = [m.group(1) for l in blk for m in [re.match(r'\s*#\s*define\s+(FABLE_\w+)\s*$', l)] if m]
        incs = [m.group(1) for l in L[g:] for m in [re.match(r'\s*#\s*include\s+"([^"]+)"', l)] if m]
        P = [x for x in dict.fromkeys(incs) if os.path.exists(f'{inc}/{x}') and any(re.search(r'\b' + m + r'\b', open(f'{inc}/{x}', encoding='utf-8', errors='replace').read()) for m in M)]
        if not P: o.write(f'{rel}\t{"+".join(gate) or "-"}\t{"+".join(M)}\t-\t-\tNO_PREREQ\t-\n'); continue
        for x in P:
            e = syn(''.join(f'#define {b}\n' for b in gate) + f'#include "{x}"\n#include "{rel}"\n', (f + '__' + os.path.basename(x)).replace('.h', ''))
            o.write(f'{rel}\t{"+".join(gate) or "-"}\t{"+".join(M)}\t{x}\t{guard(inc + "/" + x)}\t{"ERROR_FIRES" if e else "COMPILES"}\t{(e[0] if e else "-")[:150]}\n')
