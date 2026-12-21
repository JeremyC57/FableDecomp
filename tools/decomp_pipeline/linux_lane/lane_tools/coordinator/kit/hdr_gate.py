#!/usr/bin/env python3
"""hdr_gate.py (tools02 G1): the shared-header policy stop of kit/land_check.sh (CLAUDE.md shared-header rule; the n13 hole).

  hdr_gate.py snap  KIT OUT.json   before the kit's files are applied: the warning set of the HEAD text of every staged row source / test
  hdr_gate.py check KIT OUT.json   after: compare the staged text with the snapshot; exit 1 on a stop

Warnings are the verifier's own (tools/decomp_pipeline/verify_and_land.py): `SHARED_HEADER_AVAILABLE <class> (<header>)` from
shared_header_redefinitions(), and `GENERIC_STRUCT` for a throwaway struct name where engine/<module>.h exists (sources only, as the
verifier). A row source stops the run when its new text carries a warning its HEAD text lacks (a test's gained warning is a note: the verifier's
policy covers row sources, and tests model fixtures), whether or not its row is in HDR_AS_HEAD.txt: an
in-place respell may edit a local model the row already carries, never add one where a shared header exists (n13 added
`class C<Sub>BankStateBlock : public CBankStateBlock { };` on six HDR_AS_HEAD rows and passed). A new row (NEW_ROWS.tsv) listed in
HDR_AS_HEAD.txt stops the run too: it has no HEAD state to keep.
Notes (HDR_GATE.txt, no stop): a new local class that has no shared header, and members added to a local model of a class that has one
(counted as declarations inside its braces). The header test of PLAN3 section 1 is the place for those.
Owner cleanup exception (EXTRA_RULES 2026-12-21, FZ2 template-instance generator rows): a gained `SHARED_HEADER_AVAILABLE <class>` on a row
source is allowed only when that exact (address, class) pair is a line of the kit's LOCAL_MODEL_CLEANUP.tsv (address, class, header); it is
printed and written to HDR_GATE.txt as "owner cleanup exception", never silently. Every other gained warning still stops."""
import csv, json, os, re, subprocess, sys

R = os.getcwd()
sys.path.insert(0, os.path.join(R, 'tools', 'decomp_pipeline'))
import verify_and_land as V   # noqa: E402

def kit_files(kit):
    out = []
    for r in csv.DictReader(open(os.path.join(kit, 'FILES.tsv')), delimiter='\t', quoting=csv.QUOTE_NONE):
        p = r['staged_path']
        if r.get('kind') == 'delete': continue
        if p.startswith('rebuild/src/compiled/') or p.startswith('rebuild/tests/'): out.append((p, r.get('kind') or 'add'))
    return out

def catalog():
    ps = open('rebuild/build_candidates.ps1', encoding='utf-8-sig').read(); src = {}; tst = {}
    for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
        kv = dict(re.findall(r"(\w+) = '([^']*)'", blk))
        if 'Address' in kv:
            src['rebuild/src/compiled/' + kv.get('Source', '-')] = kv
            tst['rebuild/tests/' + kv.get('TestSource', '-')] = kv
    return src, tst

def module_of(path, cat):
    src, tst = cat
    kv = src.get(path) or tst.get(path)
    if kv: return kv.get('Module', '')
    return ''

def warnings(text, path, mod):
    w = set('SHARED_HEADER_AVAILABLE %s (%s)' % (sn, rel) for sn, rel in V.shared_header_redefinitions(text))
    if path.startswith('rebuild/src/compiled/') and mod:
        for sm in re.finditer(r"\b(?:struct|class)\s+([A-Za-z_]\w*)\s*\{", text):
            if sm.group(1) in V.GENERIC_STRUCT_NAMES and os.path.exists(os.path.join(R, 'rebuild', 'include', 'engine', mod + '.h')):
                w.add('GENERIC_STRUCT module=%s (use engine/%s.h)' % (mod, mod))
    return w

DEF = re.compile(r"\b(?:class|struct)\s+([A-Za-z_]\w*)\s*(?::[^{;()]*)?\{")

def local_classes(text):
    """{class: number of `;`-terminated declarations at brace depth 1 of its first definition} for each class the text defines"""
    t = V._strip_comments_and_strings(text); out = {}
    for m in DEF.finditer(t):
        i = m.end(); d = 1; n = 0
        while i < len(t) and d:
            c = t[i]
            if c == '{': d += 1
            elif c == '}': d -= 1
            elif c == ';' and d == 1: n += 1
            i += 1
        out.setdefault(m.group(1), n)
    return out

def has_header(cls):
    roots = V.shared_header_roots()
    return any((r / ('%s/%s.h' % (d, cls))).exists() for r in roots for d in V.SHARED_HEADER_DIRS)

def cleanup_pairs(*dirs):
    """(address, class) pairs of LOCAL_MODEL_CLEANUP.tsv (columns address, class, header) in the first of dirs that has one"""
    for d in dirs:
        p = os.path.join(d, 'LOCAL_MODEL_CLEANUP.tsv')
        if d and os.path.exists(p):
            out = set()
            for l in open(p, encoding='utf-8').read().splitlines()[1:]:
                q = l.split('\t')
                if len(q) >= 3 and re.fullmatch(r'(0x)?[0-9a-fA-F]{8}', q[0].strip()): out.add((q[0].strip().lower().replace('0x', ''), q[1].strip()))
            return out
    return set()

def cleanup_exception(w, addr, pairs):
    """True when gained warning w is the owner cleanup exception for row addr: SHARED_HEADER_AVAILABLE of a class listed for addr"""
    m = re.match(r'SHARED_HEADER_AVAILABLE (\S+) ', w)
    return bool(m and addr and (addr.lower(), m.group(1)) in pairs)

def path_addr(p):
    m = re.search(r'_([0-9a-f]{8})(_test)?\.cpp$', p)
    return m.group(1) if m else ''

def head_text(p):
    r = subprocess.run(['git', 'show', 'HEAD:' + p], capture_output=True)
    return r.stdout.decode('utf-8', 'replace') if r.returncode == 0 else None

def main():
    mode, kit, out = sys.argv[1:4]
    cat = catalog()
    if mode == 'snap':
        snap = {}
        for p, kind in kit_files(kit):
            t = head_text(p)
            if t is None:   # a renamed row (FILES.tsv delete + add): its HEAD state is the text at the catalog's HEAD path for that address
                m = re.search(r'_([0-9a-f]{8})(_test)?\.cpp$', p)
                kv = None
                if m:
                    for k_ in (cat[1] if m.group(2) else cat[0]).values():
                        if k_.get('Address', '').lower() == m.group(1): kv = k_; break
                if kv:
                    hp = ('rebuild/tests/' + kv.get('TestSource', '-')) if m.group(2) else ('rebuild/src/compiled/' + kv['Source'])
                    t = head_text(hp)
                    if t is not None: print('header snapshot: %s takes the HEAD text of %s (same address)' % (p, hp))
            snap[p] = None if t is None else {'w': sorted(warnings(t, p, module_of(p, cat))), 'cls': local_classes(t)}
        new_rows = set()
        nr = os.path.join(kit, 'NEW_ROWS.tsv')
        if os.path.exists(nr):
            new_rows = {l.split('\t')[0].lower() for l in open(nr).read().splitlines()[1:] if l.strip()}
        hah = os.path.join(kit, 'HDR_AS_HEAD.txt')
        hah = set(open(hah).read().split()) if os.path.exists(hah) else set()
        json.dump(snap, open(out, 'w'), indent=0)
        bad = sorted(new_rows & hah)
        print('header snapshot: %d staged sources / tests (%d new); HDR_AS_HEAD %d rows' % (len(snap), sum(v is None for v in snap.values()), len(hah)))
        if bad:
            print('HDR_GATE STOP: new rows listed in HDR_AS_HEAD.txt (a new row has no HEAD header state to keep):', *bad); sys.exit(1)
        return
    snap = json.load(open(out)); stops = []; notes = []; pairs = cleanup_pairs(kit)
    for p, kind in kit_files(kit):
        new = open(p, encoding='utf-8', errors='replace').read()
        h = snap.get(p)
        hw = set(h['w']) if h else set(); hc = h['cls'] if h else {}
        nw = warnings(new, p, module_of(p, cat)); nc = local_classes(new)
        for w in sorted(nw - hw):
            # the verifier's policy covers the row source; a test may model a fixture locally, so a test's gained warning is a note
            if p.startswith('rebuild/src/compiled/') and cleanup_exception(w, path_addr(p), pairs):
                notes.append('%s: gains %s: owner cleanup exception (LOCAL_MODEL_CLEANUP.tsv)' % (p, w)); print('owner cleanup exception: %s: %s' % (p, w)); continue
            (stops if p.startswith('rebuild/src/compiled/') else notes).append('%s: gains %s' % (p, w))
        for c, n in sorted(nc.items()):
            if c not in hc and not has_header(c): notes.append('%s: new local class %s (no shared header)' % (p, c))
            elif c in hc and has_header(c) and n > hc[c]: notes.append('%s: %d declarations added to the local model of %s, which has a shared header' % (p, n - hc[c], c))
    with open(os.path.join(os.path.dirname(out), 'HDR_GATE.txt'), 'w') as f:
        for s in stops: f.write('STOP\t' + s + '\n')
        for s in notes: f.write('NOTE\t' + s + '\n')
    print('header policy: %d staged sources / tests, %d gained warnings, %d notes (HDR_GATE.txt)' % (len(snap), len(stops), len(notes)))
    if stops:
        print(*stops[:20], sep='\n'); print('HDR_GATE STOP: a row gains a shared-header warning its HEAD text lacks (no new row-local model where a shared header exists)')
        sys.exit(1)

if __name__ == '__main__':
    main()
