# shard.py init <worktree>          : write shards/NNN.txt (1000 sorted catalog addresses each) and SHARDS.tsv
# shard.py claim <owner> start|end  : mark the first (start) or last (end) todo shard running/<owner>; print "id listfile"
# shard.py done <id> <wt>              : mark a shard done (only when every row of it has a 5-field cache entry for the worktree source)
# shard.py release <id>             : back to todo
# shard.py refresh <worktree>       : mark done every shard whose rows are all cached
# SHARDS.tsv columns: shard first last n list state owner. All edits under an flock on SHARDS.lock.
import sys, os, re, fcntl, hashlib
C = os.path.dirname(os.path.abspath(__file__)); M = C + '/SHARDS.tsv'; SZ = 1000
def rows(): return [l.split('\t') for l in open(M).read().splitlines()[1:]]
def save(rs): open(M + '.tmp', 'w').write('shard\tfirst\tlast\tn\tlist\tstate\towner\n' + ''.join('\t'.join(r) + '\n' for r in rs)); os.replace(M + '.tmp', M)
def catalog(wt):
    ps = open(wt + "/rebuild/build_candidates.ps1", encoding="utf-8-sig").read(); ent = {}
    for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
        kv = dict(re.findall(r"(\w+) = '([^']*)'", blk))
        if "Address" in kv: ent[kv["Address"].lower()] = kv
    return ent
def complete(wt, lst):
    ent = catalog(wt)
    for a in open(lst).read().split():
        try: h = hashlib.sha1(open(wt + '/rebuild/src/compiled/' + ent[a]['Source'], 'rb').read()).hexdigest()
        except (OSError, KeyError): continue
        p = f'{C}/cache/{a}.{h}.tsv'
        if not os.path.exists(p) or len(open(p).readline().rstrip('\n').split('\t')) < 5: return False
    return True
lk = open(C + '/SHARDS.lock', 'w'); fcntl.flock(lk, fcntl.LOCK_EX)
cmd = sys.argv[1]
if cmd == 'init':
    addrs = sorted(catalog(sys.argv[2])); os.makedirs(C + '/shards', exist_ok=True); rs = []
    for i in range(0, len(addrs), SZ):
        part = addrs[i:i + SZ]; f = f'{C}/shards/{i // SZ:03d}.txt'; open(f, 'w').write('\n'.join(part) + '\n')
        rs.append([f'{i // SZ:03d}', part[0], part[-1], str(len(part)), f, 'todo', '-'])
    save(rs); print(len(rs), 'shards')
elif cmd == 'claim':
    rs = rows(); order = range(len(rs)) if sys.argv[3] == 'start' else range(len(rs) - 1, -1, -1)
    for i in order:
        if rs[i][5] == 'todo':
            rs[i][5] = 'running'; rs[i][6] = sys.argv[2]; save(rs); print(rs[i][0], rs[i][4]); break
elif cmd in ('done', 'release'):
    rs = rows()
    for r in rs:
        if r[0] != sys.argv[2]: continue
        if cmd == 'done' and not complete(sys.argv[3], r[4]): r[5] = 'incomplete'; print('INCOMPLETE', r[0])
        else: r[5] = 'done' if cmd == 'done' else 'todo'; r[6] = r[6] if cmd == 'done' else '-'
    save(rs)
elif cmd == 'refresh':
    rs = rows(); n = 0
    for r in rs:
        if r[5] != 'done' and complete(sys.argv[2], r[4]): r[5] = 'done'; r[6] = r[6] if r[6] != '-' else 'census-a'; n += 1
    save(rs); print(n, 'shards marked done')
