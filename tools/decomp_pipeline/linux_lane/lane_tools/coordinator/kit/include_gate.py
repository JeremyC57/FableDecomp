#!/usr/bin/env python3
"""include_gate.py (N4_TOOLS2, FINDINGS 2026-12-16 "N1_E1C broke two landed rows"; EXTRA_RULES 2026-12-16 "A row made thin carries its
includers"): the shared gate's step 1 test of the `#include` graph a kit touches.

  include_gate.py [--root DIR] KIT      exit 0 when both checks pass; otherwise print the reasons and exit 1

KIT is the kit folder (FILES.tsv, OWNERS.tsv, ROWS.txt, NEW_ROWS.tsv). The tree is read as HEAD plus the kit's FILES.tsv overlay: a
`delete` path is gone, an `add` / `replace` path holds the kit's staged text (<kit>/stage/<path>, else FILES.tsv column 4). The gate calls
it after its FILES loop, when the tree already is that overlay; it gives the same answer before the loop (or with no gate at all, for a
dry run), because the overlay is applied in memory.

1. Includer stop. Every path the kit deletes or replaces under rebuild/src or rebuild/tests (a rename is an add plus a delete; N1_E1C
   renamed by case only) is looked up as an `#include` target in every source and test under rebuild/src and rebuild/tests, matched
   case-insensitively (the wine build resolves includes case-insensitively, so a lowercase include still reaches a case-renamed file),
   and transitively (a file that includes an includer compiles the changed text too). An include is resolved against the includer's own
   directory and rebuild/include (the build's include path), as the compiler does. An includer stops the run unless it is carried
   (advisor ruling on N4_TOOLS2, 2026-12-16):
     * delete or rename (any path change, case only included): a landed row file (catalog Source / TestSource, or a NEW_ROWS.tsv
       source / test) is carried only when its address is a kit owner (OWNERS.tsv) or kit row (ROWS.txt), so step 4 regrades it and
       steps 5 / 6 / 7b read its object; a file with no row (a rebuild/tests/portable driver, a shared fixture) only when the kit stages
       it (FILES.tsv add / replace);
     * replace (same path): also a row that step 4's `recheck.py --with-includers` regrades (naming_status.includers_of of a kit row's or
       owner's Source: exact case, transitive through sources); step 4 then needs it MATCH / RELOCATION_MATCH with PASS under strict leaf.
       Such an includer whose catalog flags differ from the replaced row's is listed `flags_differ`, not stopped: its object is not the
       one pk_all and 7b read.
   The stop names each includer's address (or `-`), the includer file and the file it includes.
2. Exact-case include check. Every staged file (FILES.tsv add / replace) and every owner's and kit row's Source / TestSource: each
   `#include "...src/compiled/..."` must name a file that exists in exact case. A target that exists only in another case (the
   0x0090010E / 0x00900533 shape), or not at all, stops.
3. Case collision. An add that differs only in case from a file the kit keeps stops (a case-insensitive build reads either).

Comment lines are skipped (`// #include` and text after `//` on a line are blanked, as naming_status.includers_map does)."""
import argparse, os, re, subprocess, sys

INC = re.compile(r'^[ \t]*#[ \t]*include[ \t]*"([^"]+)"', re.M)
CODE_EXT = ('.cpp', '.c', '.h', '.hpp', '.inl')


def tsv(path):
    if not os.path.isfile(path):
        return []
    return [l.rstrip('\n').split('\t') for l in open(path, encoding='utf-8', errors='replace') if l.strip()]


class Tree:
    """HEAD plus the kit's FILES.tsv overlay, read in memory."""

    def __init__(self, root, kit):
        self.root = root; self.kit = kit
        self.staged = {}      # path -> file holding the kit's text
        self.deleted = set(); self.replaced = set(); self.added = set()
        for q in tsv(os.path.join(kit, 'FILES.tsv')):
            if not q or q[0] == 'staged_path':
                continue
            p = os.path.normpath(q[0]); kind = q[4] if len(q) > 4 else 'add'
            if kind == 'delete':
                self.deleted.add(p); continue
            (self.replaced if kind == 'replace' else self.added).add(p)
            src = os.path.join(kit, 'stage', p)
            if not os.path.isfile(src) and len(q) > 3 and q[3]:
                src = q[3] if os.path.isabs(q[3]) else os.path.join(root, q[3])
            if not os.path.isfile(src):
                src = os.path.join(root, p)      # after the gate's loop the tree holds it
            self.staged[p] = src
        self._ls = {}
        self._low = {}        # lowercase dir -> {lowercase name: [names]} of the overlay

    def text(self, p):
        p = os.path.normpath(p)
        if p in self.staged:
            return open(self.staged[p], encoding='utf-8', errors='replace').read()
        if p in self.deleted:
            return None
        try:
            return open(os.path.join(self.root, p), encoding='utf-8', errors='replace').read()
        except OSError:
            return None

    def listing(self, d):
        """names in directory d of the overlay (d is a repo-relative path in its real case)."""
        d = os.path.normpath(d)
        if d not in self._ls:
            try:
                names = set(os.listdir(os.path.join(self.root, d)))
            except OSError:
                names = set()
            for p in self.deleted:
                if os.path.dirname(p) == d:
                    names.discard(os.path.basename(p))
            for p in self.staged:
                pd = os.path.dirname(p)
                if pd == d:
                    names.add(os.path.basename(p))
                elif (pd + os.sep).startswith(d + os.sep if d != '.' else ''):    # a staged file in a new subdirectory
                    rest = os.path.relpath(pd, d)
                    if not rest.startswith('..'):
                        names.add(rest.split(os.sep)[0])
            self._ls[d] = names
        return self._ls[d]

    def resolve(self, p):
        """('exact', real path) / ('case', real path) / (None, None) for repo-relative path p."""
        parts = os.path.normpath(p).split(os.sep)
        if parts and parts[0] == '..':
            return None, None
        cur = '.'; exact = True
        for c in parts:
            if c == '.':
                continue
            names = self.listing(cur)
            if c in names:
                m = c
            else:
                ms = sorted(x for x in names if x.lower() == c.lower())
                if not ms:
                    return None, None
                m = ms[0]; exact = False
            cur = m if cur == '.' else os.path.join(cur, m)
        return ('exact' if exact else 'case'), cur


def includes(text):
    t = re.sub(r'//[^\n]*', '', text)
    return INC.findall(t)


def targets_of(f, inc):
    """the repo-relative paths an include in file f can name: the includer's directory first, then rebuild/include."""
    out = []
    for base in (os.path.dirname(f), os.path.join('rebuild', 'include')):
        out.append(os.path.normpath(os.path.join(base, inc)))
    return out


def catalog(root):
    ps = open(os.path.join(root, 'rebuild', 'build_candidates.ps1'), encoding='utf-8-sig').read()
    byfile = {}; ent = {}
    for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
        kv = dict(re.findall(r"(\w+) = '([^']*)'", blk))
        if 'Address' not in kv:
            continue
        a = kv['Address'].lower(); ent[a] = kv
        if kv.get('Source'):
            byfile[os.path.normpath('rebuild/src/compiled/' + kv['Source']).lower()] = a
        if kv.get('TestSource'):
            byfile[os.path.normpath('rebuild/tests/' + kv['TestSource']).lower()] = a
    return ent, byfile


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--root', default='.')
    ap.add_argument('kit')
    a = ap.parse_args()
    root = os.path.abspath(a.root); kit = os.path.abspath(a.kit)
    os.chdir(root)
    tree = Tree(root, kit)
    ent, byfile = catalog(root)
    newrows = {}
    rows = tsv(os.path.join(kit, 'NEW_ROWS.tsv'))
    if rows:
        h = rows[0]
        for q in rows[1:]:
            r = dict(zip(h, q)); ad = r.get('address', '').lower()
            if r.get('source'):
                byfile[os.path.normpath('rebuild/src/compiled/' + r['source']).lower()] = ad
            if r.get('test'):
                byfile[os.path.normpath('rebuild/tests/' + r['test']).lower()] = ad
            newrows[ad] = r
    carried = {q[0].lower() for q in tsv(os.path.join(kit, 'ROWS.txt')) if q and q[0]}
    owners = {q[0].lower() for q in tsv(os.path.join(kit, 'OWNERS.tsv'))[1:] if q and q[0]}
    carried |= owners
    bad = []

    # 1. includer stop
    under = ('rebuild/src' + os.sep, 'rebuild/tests' + os.sep)
    changed = {p for p in tree.deleted | tree.replaced if p.startswith(under)}
    for p in sorted(tree.added):    # an add that differs only in case from a landed file the kit keeps: the build may read either
        if p.startswith(under) and p not in tree.deleted:
            d, b = os.path.split(p)
            for other in sorted(tree.listing(d)):
                if other != b and other.lower() == b.lower():
                    bad.append('case collision: the kit adds %s, and the tree keeps %s (a case-insensitive build reads either)'
                               % (p, os.path.join(d, other)))
    todo = set(changed); seen = set(); hits = []      # (includer, include text, included file, root: the deleted / replaced path)
    low_changed = {}; root_of = {}
    for p in changed:
        low_changed[p.lower()] = p; root_of[p] = p
    while todo:
        names = sorted({os.path.basename(p) for p in todo}); seen |= todo; todo = set()
        cands = set()
        r = subprocess.run(['git', 'grep', '--untracked', '-i', '-l', '-I', '-F'] + sum((['-e', n] for n in names), [])
                           + ['--', 'rebuild/src', 'rebuild/tests'], capture_output=True, text=True)
        if r.returncode not in (0, 1):
            print('include_gate: git grep failed: ' + r.stderr.strip()); return 2
        cands |= {os.path.normpath(x) for x in r.stdout.split()}
        lown = {n.lower() for n in names}
        for p in tree.staged:       # the kit's text, when run before the gate's loop
            t = tree.text(p)
            if t and any(n in t.lower() for n in lown):
                cands.add(p)
        for f in sorted(cands):
            if f in tree.deleted or not f.endswith(CODE_EXT):
                continue
            t = tree.text(f)
            if not t:
                continue
            for inc in includes(t):
                for cand in targets_of(f, inc):
                    tgt = low_changed.get(cand.lower())
                    if tgt and tgt != f:
                        hits.append((f, inc, tgt, root_of[tgt]))
                        if f not in seen and f not in low_changed.values():
                            low_changed[f.lower()] = f; root_of[f] = root_of[tgt]; todo.add(f)
                        break
    # who is carried (advisor ruling on N4_TOOLS2, 2026-12-16):
    #   delete / rename (any path change, case only included): the includer is a kit owner or row (OWNERS.tsv / ROWS.txt), or, a file
    #     with no row, the kit stages it;
    #   replace (same path): also an includer that step 4's `recheck.py --with-includers` regrades (naming_status.includers_of of a kit
    #     row's / owner's Source: exact case, transitive through sources), since step 4 then requires it MATCH / RELOCATION_MATCH with PASS
    #     under strict leaf, no worse than at HEAD. Such an includer whose catalog flags differ from the replaced row's is listed
    #     (`flags_differ`, not a stop): its object is not the one pk_all and 7b read.
    regraded = None
    def step4_includers():
        sys.path.insert(0, os.path.join(root, 'tools', 'decomp_pipeline'))
        import naming_status as ns     # noqa: E402
        lr = ns.landed_rows(); out = set()
        for ad in carried:
            if ad in ent and ent[ad].get('Source'):
                out.update(ns.includers_of(ent[ad]['Source'], lr))
        return out
    def flags(ad):
        return ' '.join(f for f in (ent.get(ad) or {}).get('CompilerFlags', '').split() if f not in ('/O2', '/Oy', '/W3'))
    stops = []; nflag = 0
    for f, inc, tgt, rt in sorted(set(hits)):
        ad = byfile.get(f.lower()); how = 'NOT_CARRIED'
        if ad and ad in carried:
            how = 'carried'
        elif not ad and f in tree.staged:
            how = 'carried'
        elif ad and rt in tree.replaced:
            if regraded is None:
                regraded = step4_includers()
            if ad in regraded:
                how = 'carried'
                rad = byfile.get(rt.lower())
                if rad and flags(rad) != flags(ad):
                    how = 'carried\tflags_differ (%s: "%s", replaced row %s: "%s")' % (ad, flags(ad), rad, flags(rad)); nflag += 1
        print('includer\t%s\t%s\t%s\t%s\t%s' % (ad or '-', f, inc, tgt, how))
        if how == 'NOT_CARRIED':
            stops.append('%s %s includes %s (the kit %s %s%s)' % (ad or '-', f, inc, 'deletes' if rt in tree.deleted else 'replaces', rt,
                         '' if rt == tgt else ', through ' + tgt))
    if stops:
        bad.append('includer stop: %d landed file(s) outside the kit include a file the kit deletes, renames or replaces; carry each '
                   'includer as a kit owner (OWNERS.tsv, regraded), or for a same-path replace let step 4 regrade it through an '
                   'exact-case include, or drop the row (EXTRA_RULES 2026-12-16 "A row made thin carries its includers")' % len(stops))
        bad += ['  ' + s for s in stops]

    # 2. exact-case include check: staged files + owners' and kit rows' files
    files = {p for p in tree.staged if p.endswith(CODE_EXT)}
    for ad in carried:
        kv = ent.get(ad) or {}
        nr = newrows.get(ad) or {}
        for p in (('rebuild/src/compiled/' + kv['Source']) if kv.get('Source') else None,
                  ('rebuild/tests/' + kv['TestSource']) if kv.get('TestSource') else None,
                  ('rebuild/src/compiled/' + nr['source']) if nr.get('source') else None,
                  ('rebuild/tests/' + nr['test']) if nr.get('test') else None):
            if p:
                files.add(os.path.normpath(p))
    nchk = 0
    for f in sorted(files):
        t = tree.text(f)
        if t is None:
            continue
        for inc in includes(t):
            if 'src/compiled/' not in inc.replace('\\', '/'):
                continue
            nchk += 1; best = None
            for cand in targets_of(f, inc):
                k, real = tree.resolve(cand)
                if k == 'exact':
                    best = ('exact', real); break
                if k == 'case' and best is None:
                    best = ('case', real)
            if best is None:
                bad.append('include target missing: %s includes "%s" (no such file in any case)' % (f, inc))
            elif best[0] == 'case':
                bad.append('include case mismatch: %s includes "%s", the tree spells it %s (EXTRA_RULES 2026-12-16: includes name '
                           'their target in exact case)' % (f, inc, best[1]))
    print('include_gate: %d changed path(s), %d includer line(s) (%d not carried, %d flags_differ); %d src/compiled include(s) checked '
          'in %d file(s)' % (len(changed), len(set(hits)), len(stops), nflag, nchk, len(files)))
    if bad:
        print('\n'.join(bad)); return 1
    return 0


if __name__ == '__main__':
    sys.exit(main())
