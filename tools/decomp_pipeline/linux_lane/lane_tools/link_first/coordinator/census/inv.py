# inv.py <worktree> <old_sha> <new_sha> <cache> [--apply] : rows whose cached census pairs are stale after moving the worktree from old to new.
# Stale = the row's source (or anything it #includes, transitively) changed, or its catalog entry or oracle row changed.
# A changed row source is already a cache miss (key = sha1 of the source); this adds the header-fed and catalog-fed cases.
import sys, os, re, subprocess, collections, glob
WT, OLD, NEW, CACHE = sys.argv[1:5]
def git(*a): return subprocess.run(['git', '-C', WT] + list(a), capture_output=True, text=True, check=True).stdout
changed = [p for p in git('diff', '--name-only', OLD, NEW).splitlines() if p.startswith(('rebuild/include/', 'rebuild/src/compiled/'))]
files = []
for base in ('rebuild/include', 'rebuild/src/compiled'):
    for d, _, fs in os.walk(f'{WT}/{base}'):
        for f in fs: files.append(os.path.relpath(f'{d}/{f}', WT))
byb = collections.defaultdict(list)
for f in files: byb[os.path.basename(f).lower()].append(f)
INC = re.compile(r'^\s*#\s*include\s*[<"]([^">]+)[">]', re.M)
rev = collections.defaultdict(set)   # included -> includers
for f in files:
    try: t = open(f'{WT}/{f}', errors='replace').read()
    except OSError: continue
    for inc in INC.findall(t):
        s = inc.replace('\\', '/');
        while s.startswith('../') or s.startswith('./'): s = s.split('/', 1)[1]
        for c in byb.get(os.path.basename(s).lower(), []):
            if c.lower().endswith(s.lower()): rev[c].add(f)
# INV_SKIP="<landing sha>:<header path>[,...]" (advisor 2026-12-20, B_SUBDEFRESERVE_1): a header whose only change in OLD..NEW is that one
# landing commit, and whose landing gate 4b compiled every includer at that HEAD with no difference outside the kit rows, does not purge
# its includers (the kit's own rows changed source, so they are cache misses anyway). Any other commit touching the header voids the skip.
skip = set()
for it in filter(None, os.environ.get('INV_SKIP', '').split(',')):
    sha, path = it.split(':', 1)
    touch = git('log', '--format=%H', f'{OLD}..{NEW}', '--', path).split()
    full = git('rev-parse', sha).strip()
    if touch == [full]: skip.add(path); print(f'INV_SKIP {path}: only {sha} touches it in {OLD[:10]}..{NEW[:10]}; includers not purged (cite the landing 4b log)')
    else: print(f'INV_SKIP_VOID {path}: touched by {len(touch)} commits in the window ({" ".join(x[:10] for x in touch)}); purging normally')
changed = [c for c in changed if c not in skip]
seen = set(changed); todo = list(changed)
while todo:
    x = todo.pop()
    for y in rev.get(x, ()):
        if y not in seen: seen.add(y); todo.append(y)
def cat(sha):
    ps = git('show', f'{sha}:rebuild/build_candidates.ps1')
    ent = {}
    for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
        kv = dict(re.findall(r"(\w+) = '([^']*)'", blk))
        if "Address" in kv: ent[kv["Address"].lower()] = kv
    return ent
def orc(sha):
    return {l.split('\t')[0].lower(): l for l in git('show', f'{sha}:rebuild/oracles/auto-re-candidates.tsv').splitlines()[1:]}
eo, en = cat(OLD), cat(NEW); oo, on = orc(OLD), orc(NEW)
stale = set()
why = collections.Counter()
for a, kv in en.items():
    src = 'rebuild/src/compiled/' + kv['Source']
    if a in eo and eo[a] != kv: stale.add(a); why['catalog'] += 1
    elif oo.get(a) != on.get(a): stale.add(a); why['oracle'] += 1
    elif src in seen and src not in changed: stale.add(a); why['include'] += 1
print(len(changed), 'changed files;', len(seen), 'with includers;', len(stale), 'stale rows', dict(why))
if '--apply' in sys.argv:
    n = 0
    for a in stale:
        for f in glob.glob(f'{CACHE}/{a}.*.tsv'): os.unlink(f); n += 1
    print('removed', n, 'cache files')
