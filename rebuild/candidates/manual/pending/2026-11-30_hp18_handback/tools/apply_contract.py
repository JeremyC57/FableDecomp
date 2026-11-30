#!/usr/bin/env python3
"""apply_contract.py <inc_new> <probe_dir> <contract2.tsv>...: HP8 item 1, the add-only "contract default" fix. For each PASS_* line
of contract2.py (a probe that compiles once the macros its branch's landed includers all define, and / or the shared headers that
define its missing types, are added), group by (class header, the probe's branch macros) and write ONE block at the top of
<inc_new>/<header>, before anything else:
    // Contract default (HP8 header health, 2026-11-29): ... (the branch, its includer count, the probe rows)
    #if defined(<branch macro>) && ...        (only when the probe defines branch macros)
    #ifndef <M>
    #define <M>
    #endif
    #include "<prerequisite header>"             (only for PASS_INC lines)
    #endif
A macro the includer already defined is skipped (#ifndef), and a re-included guarded header adds no tokens, so an includer that
already supplies them sees the same preprocessed text (equiv_check proves it; pin_asserts.py pins the FABLE_STATIC_ASSERT lines the
block moves). Never the repo tree. Prints one line per header. python3 -I -B."""
import sys, os, re, collections
inc, pd = sys.argv[1:3]; tsvs = sys.argv[3:]
assert os.path.realpath(inc) != os.path.realpath('/home/user/FableDecomp/rebuild/include'), 'never the repo tree'
G = collections.OrderedDict()
for t in tsvs:
    for l in open(t).read().splitlines()[1:]:
        q = l.split('\t')
        if len(q) < 5 or not q[3].startswith('PASS'): continue
        probe, hdr, n, res, added = q[:5]
        pt = open(f'{pd}/{probe}.cpp').read(); pm = tuple(re.findall(r'^#define (\w+)', pt, re.M))
        mac, _, pre = added.partition(' | ')
        mac = [] if mac.strip() in ('-', '') else mac.strip().split('+')
        pre = [] if not pre.strip() else pre.strip().split('+')
        g = G.setdefault((hdr, pm), {'mac': [], 'pre': [], 'probes': [], 'n': n})
        for m in mac:
            if m not in g['mac'] and m not in pm: g['mac'].append(m)
        for h in pre:
            if h not in g['pre']: g['pre'].append(h)
        g['probes'].append(probe.split('_')[0])
byhdr = collections.OrderedDict()
for (hdr, pm), g in G.items():
    if not g['mac'] and not g['pre']: continue
    byhdr.setdefault(hdr, []).append((pm, g))
for hdr, gs in byhdr.items():
    p = f'{inc}/{hdr}'; t = open(p, encoding='utf-8', newline='').read()
    if '// Contract default (HP8' in t: print('SKIP already', hdr); continue
    blk = []
    for pm, g in gs:
        what = ' + '.join(g['mac'] + [f'"{h}"' for h in g['pre']])
        blk.append(f"// Contract default (HP8 header health, 2026-11-29): {'the branch ' + ' + '.join(pm) if pm else 'this header'} needs {what}; its")
        blk.append(f"// {g['n']} landed includers supply them first (no includer's preprocessed text changes), so the header compiles alone")
        blk.append(f"// (gen_port probe rows {', '.join('0x' + a.upper() for a in g['probes'])}).")
        if pm: blk.append('#if ' + ' && '.join(f'defined({m})' for m in pm))
        for m in g['mac']: blk += [f'#ifndef {m}', f'#define {m}', '#endif']
        for h in g['pre']: blk.append(f'#include "{h}"')
        if pm: blk.append('#endif')
    nl = '\r\n' if '\r\n' in t[:400] else '\n'
    open(p, 'w', encoding='utf-8', newline='').write(nl.join(blk) + nl + t)
    print('EDIT', hdr, '|', ' ; '.join(f"{'+'.join(pm) or '-'}: {'+'.join(g['mac'] + g['pre'])}" for pm, g in gs))
