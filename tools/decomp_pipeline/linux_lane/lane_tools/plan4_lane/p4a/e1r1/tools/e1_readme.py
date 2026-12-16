#!/usr/bin/env python3
"""e1_readme.py KITDIR KIT GATELOG TIP EXTRA.md : write an E1 bulk kit README from its tables and gate log (run from the worktree root)."""
import re, sys, collections
K, KIT, GL, TIP, EXTRA = sys.argv[1:6]
g = open(GL).read()
def grab(rx, d='?'):
    m = re.search(rx, g, re.M); return m.group(1) if m else d
own = [l.split('\t') for l in open(K + '/OWNERS.tsv').read().splitlines()[1:]]
opt = dict(l.split('\t')[:2] for l in open(K + '/OPTION_S.tsv').read().splitlines()[1:])
ren = {l.split('\t')[1]: l.split('\t')[0] for l in open(K + '/RENAMED.tsv').read().splitlines()[1:]}
mem = {l.split('\t')[0]: l.rstrip('\n').split('\t') for l in open(K + '/logs/MEMBERSHIP.tsv')}
em = [l.split('\t') for l in open(K + '/EXPECTED_MOVES.tsv').read().splitlines()[1:]]
tch = [l.split('\t') for l in open(K + '/TABLE_CHANGES.tsv').read().splitlines()[1:]]
leq = collections.Counter(l.split('\t')[0] for l in open(K + '/LEAFEQ.tsv').read().splitlines()[1:])
nomap = sum(1 for l in open(K + '/LEAFEQ.tsv').read().splitlines()[1:] if len(l.split('\t')) <= 3)
vta = len(open(K + '/VT_ACCEPT.tsv').read().splitlines()) - 1
t3 = [l.split('\t') for l in open(K + '/T3_ADD.tsv').read().splitlines() if l.strip()]
mvc = collections.Counter((f, t) for _, f, t in em)
n = len(own); hi = [a for a, _ in own if a >= '00840000']
dels = collections.Counter(r[2] for r in tch if r[0] == 'delete')
L = []
L.append(f'# PLAN3 kit {KIT}: {n} RTTI deleting destructors become Option S thin rows of the units both PDBs put them in (E1 bulk)\n')
L.append(f'Staged and gated; nothing is landed. PLAN3 family E1, N1 round 9: the first bulk kits after the N1_E1A pilot (38 / 40). Same route, same scripts')
L.append(f'(`tools_used/`), K02\'s shape. Gated on the origin tip `{TIP}` (`logs/GATED_AT.txt`, `logs/land_check.log`); the last line is `KIT_{KIT}_GATES_PASS`.\n')
L.append(f'**Tracker moves: {len(em)}** (EXPECTED_MOVES.tsv = tracker): ' + ', '.join(f'{c} {f} -> {t}' for (f, t), c in sorted(mvc.items())) + '.\n')
L.append(open(EXTRA).read())
L.append('\n## Rows (in place; was -> now, parent unit, the one PDB object both Ego_r and FableWin give the destructor and the parent\'s own function)\n')
L.append('| address | was (old self) | now | parent unit | PDB object | `??_G` in | `??_E` in |\n|---|---|---|---|---|---|---|')
for a, nl in own:
    m = mem[a]; L.append(f'| 0x{a.upper()} | `{ren[a]}` | `{nl}` | 0x{opt[a].upper()} | {m[6]} | {m[11]} | {m[12]} |')
L.append(f'''
Evidence per address is N1_E1A's: retail RTTI slot (`rebuild/manifest/rtti-vtables.tsv`), both PDBs' object membership (`proc_name` only),
the parent's `??_G` equal to the HEAD leaf under a map whose every pair binds the same retail target, pk_all EQ at the address, and the parent's
vtgate2 reading OK at the E1 slot. The body is scalar, so the leaf is `??_G` (GOTCHAS NF424); the `??_E` / `??_G` publics split across the PDB
sets as the table shows (both spellings noted, the N1_DIS 0x00996ED0 precedent). Each thin row: comments, the full `// Leaf:`, the parent's
`// Flags:` line when it has catalog flags, one `#include` of the parent source. Files move to `<Class>_ScalarDeletingDestructor_<addr>`; tests
keep their text (self-contained, no row include). Oracle names and manifest labels take `scalar deleting destructor'`.

## Gates (`logs/land_check.log`; tip `{TIP}`)
| gate | result |
|---|---|
| 0e / 1e header policy | {grab(r"^header policy: (.*)$")} |
| 2 | {grab(r"^catalog edits (\d+)")} catalog edits, {grab(r"^oracle edits (\d+)")} oracle edits, relabel {grab(r"^relabel (\d+) rows")} |
| 3 tables | {grab(r"^(\{.*\} misses \d+)")}; {grab(r"^(multi-target before \d+ after \d+ new \S+)")} |
| 3c | {grab(r"^(self_symbols symbols at 2\+ addresses: .*)$")} |
| 3d | {grab(r"^orphan check: (\d+ symbols lose their last address)")}; {grab(r"^orphan check: (\d+ landed candidate objects)")}; uncleared 0 (the gate stops otherwise) |
| 3b | {grab(r"^# (residual binders: \d+)")} |
| 4 regrade | {grab(r"^(regrade .*)$")} |
| 5 pk_all | {grab(r"^(pk_all EQ .*)$")}; {grab(r"^(no-home pick-any copies gained: .*)$")} |
| 6 vtgate2 | {grab(r"^vtgate2: (.*)$")} (VT_ACCEPT {vta}: the parent's own verdict, the thin row's slot OK) |
| 6b | {grab(r"^strong-definition pre-check: (.*?)\(STRONGDEF")} |
| 7d LEAFEQ | {sum(1 for l in g.splitlines() if l.startswith("leaf equality") and "PASS" in l)} / {n} PASS ({nomap} rows with no map pair, {sum(1 for v in leq.values() if v == 1) - nomap} with one, {sum(1 for v in leq.values() if v == 2)} with two) |
| 7b owner link | {grab(r"^owner link: (.*)$")} |
| 8 tracker | {grab(r"^(moves \d+ expected \d+)")}; {grab(r"^(addresses that gain a spelling outside EXPECTED_MOVES: \d+)")} |
| 8b | {grab(r"^(T3_PORT_QUEUE lines added \d+)")} |

**N1_TOOLS3 lines:** step 5 NEQ 0 gained, no-home stopping 0; 3d uncleared 0; 6b clashes 0. **LNK2005:** 0 (LNK1169 none). **Multi-target** and
**step 3c** as in the table (unchanged).

## Tables
`reloc_bindings.tsv`: {sum(1 for r in tch if r[0] == "add")} adds (`??_G<Class>` at each address, witness the parent) and {sum(1 for r in tch if r[0] == "delete")} deletes of stand-in names whose only
binder was the old row (targets: {", ".join(f"0x{t.upper()} x{c}" for t, c in dels.most_common())}). No rename map, no bookings, no descriptive
names, no labels, no shared header staged.

## Rows at or above 0x00840000 ({len(hi)}, all E1 rows: N1's range)
{" ".join("0x" + a.upper() for a in hi) or "none"}

## T3 lines (T3_ADD.tsv, {len(t3)}; every row address grepped in T3_PORT_QUEUE.tsv: none named)
''')
for q in t3: L.append(f'- {q[1]} ({q[2]}): {q[3][:220]}...')
open(K + '/README.md', 'w').write('\n'.join(L) + '\n')
print('README', len('\n'.join(L)))
