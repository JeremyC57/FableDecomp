#!/usr/bin/env python3
"""port483.py <batch> <spec.tsv>: NF483 generic route-B class-port generator (generalises port_inv482.py from CTCInventoryBase to any
base whose engine header has a landed polymorphic opt-in). spec.tsv columns (tab, '#' comments):
  address  derived_leaf  stub  base_qualified  block_json_key_or_file  extra_deletes(;-sep regex, may be empty)
For each row (HEAD source = the catalog's landed source):
  1. the local stand-in `struct|class <stub> ... };` (balanced braces) is removed; the landed includer's define block (blocks.json key
     `<header>|<guards>`, or a file of lines) is inserted at its place, after a provenance comment; extra_deletes regexes are removed;
  2. the derived local model's base `<stub>` becomes `<base_qualified>` (or `: public <base>` is added when it has none); every qualified
     `<stub>::f(` becomes `<base_qualified>::f(`;
  3. derived fields that lay inside the base (HEAD clang record layout offset < sizeof(base) under the new TU) are dropped; a pad
     `unsigned char _pad_0x<s>[0x<first> - 0x<s>]` fills sizeof(base) .. the first kept field;
  4. clang record layout HEAD v new: every kept field at its HEAD offset and the same sizeof -> batches/<b>/evidence/layout_<a>.txt.
Writes batches/<b>/rows/<a>.cpp, batches/<b>/orig/rows/<a>.cpp (+ orig/tests), work/port_<b>.tsv (address, verdict, detail)."""
import sys, os, re, json, shutil, subprocess, csv
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import nf
A = str(nf.A); R = '/home/user/FableDecomp'; S = str(nf.S)
CL = ['clang++', '-target', 'i686-pc-windows-msvc', '-fms-extensions', '-fms-compatibility', '-fms-compatibility-version=13.10', '-fsyntax-only',
      '-w', '-Wno-address-of-temporary', '-Xclang', '-fno-wchar', '-I' + R + '/rebuild/include', '-I' + R + '/rebuild/src/compiled',
      '-isystem', S + '/wine/vc71/include', '-Xclang', '-fdump-record-layouts']
blocks = json.load(open(A + '/work/blocks.json'))
EXTRA = {}   # address -> extra landed opt-in macros (filled by optin483.py: work/extra_<batch>.tsv)
if os.path.exists(A + '/work/extra_%s.tsv' % sys.argv[1]):
    for l in open(A + '/work/extra_%s.tsv' % sys.argv[1]):
        if l.strip(): EXTRA.setdefault(l.split()[0], []).extend(l.split()[1:])
def balanced_end(t, i):
    d = 0
    for j in range(i, len(t)):
        if t[j] == '{': d += 1
        elif t[j] == '}':
            d -= 1
            if d == 0: return j
    return -1
def layout(path, cls):
    probe = path[:-4] + '_probe.cpp'   # the probe copy forces the record layout dump (sizeof); the row text itself is not changed
    open(probe, 'w').write(open(path, encoding='utf-8').read() + '\nint z483_sizeof_probe = sizeof(%s);\n' % cls)
    p = subprocess.run(CL + [probe], capture_output=True, text=True, timeout=300)
    errs = [l for l in p.stderr.splitlines() if ' error: ' in l]
    out = {}
    for blk in p.stdout.split('*** Dumping AST Record Layout'):
        lines = blk.strip('\n').splitlines()
        if not lines: continue
        m = re.match(r'\s*0 \| (?:class|struct) (\S+)$', lines[0])
        if not m or m.group(1) not in (cls, cls.split('::')[-1]): continue
        fields = []; size = None; base_size = {}
        for l in lines[1:]:
            mm = re.match(r'\s*(\d+) \|( +)(.*)$', l)
            if mm:
                depth = (len(mm.group(2)) - 1) // 2; off = int(mm.group(1)); what = mm.group(3)
                if depth == 1 and not re.search(r'\((primary |non-virtual |virtual )?base\)|vftable pointer\)|\(vfptr\)', what):
                    fn = re.search(r'(\w+)(\s*\[\d+\])?$', what)
                    if fn: fields.append((off, fn.group(1), what))
                if depth == 1 and re.search(r'base\)', what): base_size[what] = off
            ms = re.search(r'\[sizeof=(\d+)', l)
            if ms: size = int(ms.group(1))
        out = {'fields': fields, 'size': size}
        break
    return out, errs
def sizeof_base(path, base):
    p = subprocess.run(CL + [path], capture_output=True, text=True, timeout=300)
    for blk in p.stdout.split('*** Dumping AST Record Layout'):
        lines = blk.strip('\n').splitlines()
        if lines and re.match(r'\s*0 \| (?:class|struct) (?:\w+::)*%s$' % re.escape(base), lines[0]):
            for l in lines:
                ms = re.search(r'\[sizeof=(\d+)', l)
                if ms: return int(ms.group(1))
    return None
b, spec = sys.argv[1:3]; B = A + '/batches/' + b
for d in ('rows', 'orig/rows', 'orig/tests', 'evidence'): os.makedirs(os.path.join(B, d), exist_ok=True)
rep = open(A + '/work/port_%s.tsv' % b, 'a')
for r in csv.reader(open(spec), delimiter='\t'):
    if not r or r[0].startswith('#'): continue
    a, leaf, stub, base, bk = r[:5]; extra = [x for x in (r[5].split(';') if len(r) > 5 else []) if x]
    try:
        src = open(nf.src_of(a), encoding='utf-8').read(); s = src
        lines = blocks[bk][1] if bk in blocks else [l.rstrip('\n') for l in open(bk)]
        pre = ('// NF483 class port (2026-11-28, route B / R482-1): the base is the shared %s (its engine header under the landed define\n'
               '// block below, copied from the landed includer %s), replacing this row\'s stand-in `%s`; %s stays the row\'s local\n'
               '// retail-offset model, now derived from it, so its override is virtual (the Ego_r / FableWin U spelling of the self).\n') % (
               base, blocks[bk][0] if bk in blocks else os.path.basename(bk), stub, leaf)
        hdr_inc = [l for l in lines if '#include' in l][-1]
        incm = re.search(r'^[ \t]*' + re.escape(hdr_inc.strip()) + r'[^\n]*\n', s, re.M)
        if incm:   # the row already includes the base header without the opt-in: the define lines go just before that include
            dl = [l for l in lines if re.match(r'\s*#\s*define', l) and not re.search(r'^[ \t]*' + re.escape(l.strip()) + r'\b', s[:incm.start()], re.M)]
            dl += ['#define %s   // NF483: landed opt-in (declares a member this row uses)' % x for x in EXTRA.get(a, [])]
            s = s[:incm.start()] + pre.replace('block below', 'block: the opt-in defines below') + '\n'.join(dl) + '\n' + s[incm.start():]
            pre = None
        else:
            pre += '\n'.join(lines + ['#define %s   // NF483: landed opt-in (declares a member this row uses)' % x for x in EXTRA.get(a, [])][:0]) + '\n'
            if EXTRA.get(a):
                hi = pre.rfind('#include'); pre = pre[:hi] + ''.join('#define %s   // NF483: landed opt-in (declares a member this row uses)\n' % x for x in EXTRA[a]) + pre[hi:]
        m = None if pre is None else re.search(r'^[ \t]*(struct|class) %s\b[^;{]*\{' % re.escape(stub), s, re.M) if stub != '-' else None
        if m:
            e = balanced_end(s, m.end() - 1); semi = s.index(';', e)
            end = semi + 1 + (1 if s[semi + 1:semi + 2] == '\n' else 0)
            s = s[:m.start()] + pre + s[end:]
        elif pre is not None:
            hm0 = re.search(r'^[ \t]*(class|struct) %s\b' % re.escape(leaf), s, re.M)
            s = s[:hm0.start()] + pre + '\n' + s[hm0.start():]
        for x in extra:
            s2 = re.sub(x, '', s, count=1, flags=re.M | re.S); assert s2 != s, ('extra not found', x); s = s2
        hm = re.search(r'^([ \t]*(?:class|struct) %s)\s*(:[^{;]*)?\{' % re.escape(leaf), s, re.M)
        assert hm, 'derived model not found'
        bl = hm.group(2)
        if stub != '-' and bl and re.search(r'\b%s\b' % re.escape(stub), bl):
            nbl = re.sub(r'\b%s\b' % re.escape(stub), base, bl, count=1)
        elif not bl: nbl = ' : public %s ' % base
        else: raise AssertionError('derived base list `%s` does not name the stub' % bl.strip())
        if not nbl.rstrip().endswith(' '): nbl = nbl.rstrip() + ' '
        s = s[:hm.start(2) if bl else hm.end(1)] + (nbl if bl else nbl) + s[hm.end(2) if bl else hm.end(1):]
        if stub != '-' and stub != base:
            s = re.sub(r'(?<![\w:])%s::(~?\w+)' % re.escape(stub), base + r'::\1', s)
        # field pass: HEAD layout of the derived class, sizeof(base) under the new TU
        tmp = A + '/work/port_tmp'; os.makedirs(tmp, exist_ok=True)
        hp = tmp + '/%s_head.cpp' % a; npth = tmp + '/%s_new.cpp' % a
        shutil.copy(nf.src_of(a), hp); open(npth, 'w').write(s)
        hl, herr = layout(hp, leaf); bsz = sizeof_base(npth, base.split('::')[-1])
        if not hl.get('fields') and hl.get('size') is None: raise AssertionError('no HEAD layout of %s (clang: %s)' % (leaf, herr[:1]))
        assert bsz, 'no sizeof(base) from the new TU (clang errors?)'
        drop = [f for f in hl.get('fields', []) if f[0] < bsz]
        keep = [f for f in hl.get('fields', []) if f[0] >= bsz]
        hm = re.search(r'^[ \t]*(?:class|struct) %s\s*:[^{;]*\{' % re.escape(leaf), s, re.M); bstart = hm.end(); bend = balanced_end(s, hm.end() - 1)
        body = s[bstart:bend]
        for off, name, what in drop:
            body2 = re.sub(r'^[ \t]*[^;\n(){}]*?\b%s\b(\s*\[[^\]]*\])?\s*;[^\n]*\n' % re.escape(name), '', body, count=1, flags=re.M)
            assert body2 != body, 'cannot drop field %s' % name; body = body2
        open(npth, 'w').write(s[:bstart] + body + s[bend:])
        nl0, nerr0 = layout(npth, leaf)   # without a pad: where the first kept field lands after every base (MI-safe)
        pad = ''
        if keep and not nerr0:
            got = [o for o, n, _ in nl0.get('fields', []) if n == keep[0][1]]
            if got and keep[0][0] > got[0]:
                pad = '\n    unsigned char _pad_0x%x[0x%x - 0x%x];   // NF483: the derived model\'s bytes from the end of its bases\n' % (got[0], keep[0][0], got[0])
        s = s[:bstart] + pad + body + s[bend:]
        open(npth, 'w').write(s)
        nl, nerr = layout(npth, leaf)
        ok = not nerr and nl.get('size') == hl.get('size') and all(any(o == ko and n == kn for o, n, _ in nl['fields']) for ko, kn, _ in keep)
        ev = 'HEAD sizeof %s fields %s\nNEW  sizeof %s fields %s\nsizeof(base) %s dropped %s\nnew errors: %s\n' % (
            hl.get('size'), [(hex(o), n) for o, n, _ in hl.get('fields', [])], nl.get('size'), [(hex(o), n) for o, n, _ in nl.get('fields', [])],
            hex(bsz), [n for _, n, _ in drop], nerr[:5])
        open(B + '/evidence/layout_%s.txt' % a, 'w').write(ev)
        open(B + '/rows/%s.cpp' % a, 'w', encoding='utf-8').write(s)
        shutil.copy(nf.src_of(a), B + '/orig/rows/%s.cpp' % a)
        t = nf.test_of(a)
        if t and t.exists(): shutil.copy(t, B + '/orig/tests/%s_test.cpp' % a)
        rep.write('%s\t%s\t%s\n' % (a, 'LAYOUT_OK' if ok else 'LAYOUT_FAIL', ('; '.join(nerr[:2]) if nerr else 'size %s->%s drop %s' % (hl.get('size'), nl.get('size'), [n for _, n, _ in drop]))))
        print(a, 'OK' if ok else 'FAIL', nerr[:1])
    except Exception as ex:
        rep.write('%s\tGEN_FAIL\t%s\n' % (a, str(ex)[:300])); print(a, 'GEN_FAIL', str(ex)[:200])
