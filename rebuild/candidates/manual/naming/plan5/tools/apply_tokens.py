#!/usr/bin/env python3
"""apply_tokens.py: the PLAN5 deterministic renamer (section 5.4). The agent decides names; this script renames.

Input: a MAP.tsv with columns `old_token  new_token  [note]` (header line optional). Every old token is replaced as a whole C++
identifier (word boundaries, so `CObject_00c36480` never touches `CObject_00c364801`), in code only (the text after `//` on a
line is kept: history notes such as "Was the placeholder ..." stay true; --comments renames there too), in every file under rebuild/src, rebuild/tests
and rebuild/include that contains it, or only in the files given with --files.

Safety rules (each refusal is one `REFUSE` line; nothing is written when any line is refused):
  UNIQUE     the old token must carry an address (6 to 8 hex digits), so it is unique by construction; a short or reused name
             (`T`, `Host`, `field_10`) needs an AST (the clang-rename pilot) or --allow-short with --files naming the exact files
  COLLIDE    the new token must not already exist as an identifier under rebuild/ (one name, one address), unless --allow-existing
             (a class move onto a landed PDB name: the decision's ONE_ADDRESS check covers it)
  CHAIN      no new token may be another line's old token (renames apply in one pass, not in sequence)
  ABSENT     the old token must occur in at least one file in scope
  STANDIN    the new token must not itself be a placeholder (the placeholder_gate pattern: Unproven*, CClass_<addr>, sub_<addr>, ...)
Output: `EDIT <path> <count>` per edited file, then a summary; --dry-run writes nothing. Then prove the rows with respell_batch.py
build (objeq_rename / leafeq) and the kit gate; this script proves nothing about bytes.

Usage (from the worktree root): python3 apply_tokens.py [--dry-run] [--comments] [--allow-short] [--allow-existing] [--files LIST.txt] MAP.tsv
"""
import os, re, subprocess, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), *(['..'] * 6), 'tools', 'decomp_pipeline', 'linux_lane',
                                'lane_tools', 'coordinator', 'kit'))
from placeholder_gate import PAT as PLACEHOLDER

ADDR = re.compile(r'[0-9a-fA-F]{6,8}')
IDENT = re.compile(r'^[A-Za-z_][A-Za-z0-9_]*$')
ROOTS = ['rebuild/src', 'rebuild/tests', 'rebuild/include']


def grep_files(tok):
    r = subprocess.run(['git', 'grep', '-l', '-w', '-F', '-e', tok, '--'] + ROOTS, capture_output=True)
    return [l for l in r.stdout.decode().splitlines() if l]


def main():
    a = sys.argv[1:]
    dry = '--dry-run' in a; com = '--comments' in a; short = '--allow-short' in a; exist = '--allow-existing' in a
    files = None
    if '--files' in a:
        i = a.index('--files'); files = [l.strip() for l in open(a[i + 1]) if l.strip()]; del a[i:i + 2]
    a = [x for x in a if not x.startswith('--')]
    if len(a) != 1: sys.exit(__doc__)
    pairs = []
    for l in open(a[0]):
        x = l.rstrip('\n').split('\t')
        if len(x) < 2 or x[0] in ('old_token', '') or l.startswith('#'): continue
        pairs.append((x[0].strip(), x[1].strip()))
    refuse = []
    olds = {o for o, _ in pairs}
    for o, n in pairs:
        if not IDENT.match(o) or not IDENT.match(n): refuse.append(('IDENT', o, n)); continue
        if not ADDR.search(o) and not (short and files): refuse.append(('UNIQUE', o, 'no address in the old token'))
        if n in olds: refuse.append(('CHAIN', o, n))
        if PLACEHOLDER.fullmatch(n): refuse.append(('STANDIN', o, '%s is a placeholder' % n))
        if not exist and grep_files(n): refuse.append(('COLLIDE', o, '%s already exists under rebuild/' % n))
    if len({o for o, _ in pairs}) != len(pairs): refuse.append(('DUP', '-', 'an old token appears twice'))
    plan = {}
    for o, n in pairs:
        scope = [f for f in (files if files is not None else grep_files(o)) if os.path.isfile(f)]
        hit = [f for f in scope if re.search(r'\b%s\b' % re.escape(o), open(f, encoding='utf-8', errors='surrogateescape').read())]
        if not hit: refuse.append(('ABSENT', o, 'not found in scope'))
        for f in hit: plan.setdefault(f, []).append((o, n))
    for r in refuse: print('REFUSE\t%s\t%s\t%s' % r)
    if refuse: print('apply_tokens: %d refusals, nothing written' % len(refuse)); sys.exit(1)
    total = 0
    for f, subs in sorted(plan.items()):
        raw = open(f, 'rb').read(); t = raw.decode('utf-8', 'surrogateescape'); c = 0
        lines = t.split('\n')
        for j, line in enumerate(lines):
            code, sep, rest = (line, '', '') if com else line.partition('//')
            for o, n in subs:
                code, k = re.subn(r'\b%s\b' % re.escape(o), n, code); c += k
            lines[j] = code + sep + rest
        t = '\n'.join(lines)
        if c == 0: continue
        if not dry: open(f, 'wb').write(t.encode('utf-8', 'surrogateescape'))
        total += c; print('EDIT\t%s\t%d' % (f, c))
    print('apply_tokens: %d tokens, %d files, %d replacements%s' % (len(pairs), len(plan), total, ' (dry run)' if dry else ''))


if __name__ == '__main__':
    main()
