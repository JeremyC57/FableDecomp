# fixbad.py <megadir> : after trk.sh, read TRACKER_BAD.txt; the rows whose renames touch a bad address are appended to data/held_split.tsv
# (address <TAB> reason). Prints how many rows were held; 0 = the set is clean.
import os, sys, re, collections
S = os.environ['S']; M = sys.argv[1]; D = S + '/naming/data/'
bad = {}
for l in open(M + '/TRACKER_BAD.txt').read().splitlines():
    q = l.split(' ', 2); bad[q[1]] = l[:400]
if os.path.exists(M + '/apply_table_shadow.log'):
    pass
ren = [l.split('\t') for l in open(M + '/RENAMES.tsv').read().splitlines()[1:]]
hold = collections.defaultdict(list)
for r in ren:
    if r[1] in bad: hold[r[0]].append(bad[r[1]])
# a bad address none of whose renamers is found: its own row
for t in bad:
    if not any(r[1] == t for r in ren): hold[t].append(bad[t] + ' (no renaming row found: the address itself)')
with open(D + 'held_split.tsv', 'a') as f:
    for a, v in sorted(hold.items()): f.write(f'{a}\t{" ;; ".join(sorted(set(v)))}\n')
print(len(hold), 'rows held for', len(bad), 'bad addresses')
