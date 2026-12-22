#!/usr/bin/env python3
"""funclet_row.py <address> <source at HEAD> <new source> <kit> <self_symbols.tsv at HEAD> <head leaf> : how land_check step 7d compares
one LEAFEQ.tsv row. Prints nothing (exit 0) for an ordinary row, `--eh --funclet 0x<offset> --parent <kit> <parent>` for an
EH funclet row (exit 0), or the reason why the row may not be in LEAFEQ.tsv (exit 1). respell_batch.py step 3 reads the same functions, so the builder and the gate have one rule.

An EH funclet row (`// EH unwind funclet @ 0x...` or `// EH funclet @ 0x...` in the leading comment block) has no code of its own: it includes the
source of its parent function, and its bytes stand in the .text$x tied to that function. When the parent becomes part of a unit, the row's object
gains the unit's other functions; when the parent's class model changes, other parts of the object change. Then the whole-object comparison (7c) cannot
apply. leafeq.py --eh takes its place only when all of this holds:
  1. the source is nothing but the include of another row's source, at HEAD and new, of the same parent, and that parent is the one the comment names;
  2. the parent is a row of the kit (rows.txt) with its own LEAFEQ.tsv line, or it stands in the kit's OPTION_S.tsv, as a thin row or as the unit's
     source. A line whose thin row is itself a funclet row does not count: every funclet row has such a line for its own parent;
  3. the head leaf given is the parent: leaf_of() gives its name at HEAD;
  4. in the OPTION_S.tsv case the kit moves at least one function into that unit: a thin row of it whose source at HEAD was not yet the include of the unit. A unit that was
     whole at HEAD keeps its funclet rows in step 7c;
  5. the comment gives the funclet's offset in the parent's block.
Any other funclet row stays in step 7c."""
import glob, os, re, subprocess, sys
SRC = 'rebuild/src/compiled/'
def is_funclet(text): return bool(re.match(r'(?://[^\n]*\n)*?// EH (?:unwind )?funclet @ 0x[0-9A-Fa-f]+\b', text.replace('\r\n', '\n')))
def included(text):
    """the row source this text includes when it holds nothing else but comments, else ''"""
    code = [l.strip() for l in text.splitlines() if l.strip() and not l.strip().startswith('//')]
    m = re.fullmatch(r'#[ \t]*include[ \t]*"\.\./src/compiled/([^"]+)"(?:[ \t]*//.*)?', code[0]) if len(code) == 1 else None
    return m.group(1) if m else ''
def address(path):
    m = re.search(r'_([0-9a-f]{8})\.cpp$', path); return m.group(1) if m else ''
def named_parent(text):
    m = re.search(r'\(parent @ 0x([0-9A-Fa-f]{8})\)', text); return m.group(1).lower() if m else ''
def offset(text):
    m = re.search(r'funclet block offset 0x([0-9A-Fa-f]+)', re.sub(r'\s*\n//\s*', ' ', text.replace('\r\n', '\n'))); return int(m.group(1), 16) if m else None
def row_text(a):
    for p in glob.glob('%s%s/%s/*_%s.cpp' % (SRC, a[:2], a[2:4], a)): return open(p, encoding='utf-8', errors='replace').read()
    return ''
def git_text(s): return subprocess.run(['git', 'show', 'HEAD:' + SRC + s], capture_output=True).stdout.decode('utf-8', 'replace')
def head_row_text(a):
    for p in glob.glob('%s%s/%s/*_%s.cpp' % (SRC, a[:2], a[2:4], a)): return git_text(p[len(SRC):])
    return ''
def unit_rows(pairs, text=row_text, head_text=head_row_text):
    """row -> True when the kit moves a function into its unit, else False, for the rows of OPTION_S.tsv, thin and parent, without the lines of funclet rows"""
    ls = [(t, p) for t, p in pairs if not is_funclet(text(t))]; new = {p for t, p in ls if address(included(head_text(t))) != p}
    return {a: p in new for t, p in ls for a in (p, t)}
def option_s(path):
    if not os.path.exists(path): return []
    return [(q[0].strip().lower(), q[1].strip().lower()) for q in (l.split('\t') for l in open(path, encoding='utf-8').read().splitlines()) if len(q) > 1 and q[0] != 'thin']
def leafeq_rows(kit):
    """the rows of the kit (rows.txt) that have a line in its LEAFEQ.tsv"""
    rd = lambda f: open(os.path.join(kit, f), encoding='utf-8').read().splitlines() if os.path.exists(os.path.join(kit, f)) else []
    return {l.split('\t')[0] for l in rd('LEAFEQ.tsv')} & {l.strip() for l in rd('rows.txt')}
def key(head, new, units, proven=()):
    """(parent, offset, '') for a funclet row that takes --eh, else ('', None, reason); not for ordinary rows. units: unit_rows; proven: leafeq_rows"""
    h, n = included(head), included(new); p = address(h)
    if not h or not n: return '', None, 'EH funclet row: its source is not only the include of its parent'
    if not p or address(n) != p or named_parent(head) != p: return '', None, 'EH funclet row: the parent differs (included 0x%s, new 0x%s, comment 0x%s)' % (p, address(n), named_parent(head))
    if p in proven: pass
    elif p not in units: return '', None, 'EH funclet row: its parent 0x%s has no LEAFEQ.tsv line as a row of the kit and is no thin row and no unit of OPTION_S.tsv; the row stays in step 7c' % p
    elif not units[p]: return '', None, 'EH funclet row: the kit moves no function into the unit of its parent 0x%s; the row stays in step 7c' % p
    if offset(head) is None: return '', None, 'EH funclet row: no `funclet block offset` in its comment'
    return p, offset(head), ''
def leaf_of(o, parent, selfs, parent_text):
    """the name of the parent function at HEAD: its line of self_symbols.tsv, else the full name in its source's `// Leaf:`, else the funclet row's line of
    self_symbols.tsv. That line comes last: 30 landed funclet rows have one that names another function of the parent's file (first 0x01216500)"""
    m = re.search(r'^// Leaf:[ \t]*(\S+)', parent_text, re.M); lf = m.group(1) if m else ''
    return selfs.get(parent) or (lf if lf.startswith(('?', '_', '@')) else '') or selfs.get(o) or ''
def options(parent, off, kit):
    """the leafeq.py options of an EH funclet row; kit: the directory with rows.txt, LEAFEQ.tsv and HOME_CHANGE.tsv"""
    return ['--eh', '--funclet', hex(off), '--parent', kit, parent]
def main(o, head, new, kit, selfp, leaf, parent_head):
    rd = lambda p: open(p, encoding='utf-8', errors='replace').read()
    h = rd(head)
    if not h: return 'no source at HEAD'
    if not is_funclet(h) and not is_funclet(rd(new)): return None
    p, off, why = key(h, rd(new), unit_rows(option_s(os.path.join(kit, 'OPTION_S.tsv'))), leafeq_rows(kit))
    if why: return why
    selfs = {q[0]: q[1] for q in (l.split('\t') for l in rd(selfp).splitlines()) if len(q) > 1}
    w = leaf_of(o, p, selfs, parent_head(included(h)))
    if leaf != w: return 'EH funclet row: the head leaf %s is not its parent 0x%s, %s' % (leaf[:100], p, w[:100] or 'which has no name')
    print(' '.join(options(p, off, kit))); return None
if __name__ == '__main__':
    if len(sys.argv) != 7: sys.exit(__doc__)
    w = main(*sys.argv[1:7], git_text)
    if w: print(w); sys.exit(1)
