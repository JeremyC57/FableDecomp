import sys, os, collections
S, H = sys.argv[1:]
D = S + '/w22/agentNF568'
os.makedirs(D + '/evidence', exist_ok=True)
cen = open(S + '/w22/agentNF567/evidence/census_008424f0/census.txt').read().split('\n== ')
pav = [l.split()[0] for l in cen[2].splitlines()[1:] if l.strip().endswith(' U')]
pvc = [l.split()[0] for l in cen[3].splitlines()[1:] if l.strip().endswith(' U')]
assert len(pav) == 23 and len(pvc) == 2, (len(pav), len(pvc))
AAV = '??0CCreatureAction_PlayAnimation@@QAE@AAVCThingCreatureBase@@ABVCCharString@@ABVCSoundPair@@_N33JJ@Z'
rows = [('0x008424F0', 'F567-4 unit (self)', 'self respell PAV -> AAV ' + AAV + ' (Ego_r 0x0051CA00 + FableWin 0x01DDEED0). One unit with the 25 binders below; R522-6: a partial unit may land only if every binder left on the old spelling still resolves (state it), else all-or-nothing')]
for a in pav: rows.append(('0x' + a.upper(), 'F567-4 unit (PAV binder)', 'rebind the PlayAnimation ctor call to the AAV spelling (pass the creature by reference as the PDB declares)'))
for a in pvc: rows.append(('0x' + a.upper(), 'F567-4 unit (PAVCThing binder)', 'rebind the PAVCThing ctor call to the AAV spelling; the argument is a CThing* today: prove the creature type first (else held)'))
bin_ = [l.rstrip('\n').split('\t') for l in open(S + '/r29/nf568_bin.tsv')]
by = collections.defaultdict(list)
for r in bin_: by[r[2]].append(r)
top = [kv for kv in sorted(by.items(), key=lambda kv: (-len(kv[1]), kv[0])) if len(kv[1]) >= 4]
for b, v in top:
    tg = '; '.join('0x%s: %s -> %s [%s]' % (r[1].upper(), r[3], r[4], r[5]) for r in v)
    rows.append(('0x' + b.upper(), 'one-binder closure (%d targets; OPEN.tsv after hp35)' % len(v),
                 'this landed row is the only binder of each target\'s non-PDB spelling; rebind each call to the target\'s PDB self (target: binder spelling -> PDB self [fix kind]). %s' % tg))
with open(D + '/POOL.tsv', 'w') as o:
    o.write('address\tsource\troute\n')
    for p in rows: o.write('\t'.join(p) + '\n')
src = open(S + '/w22/agentNF567/BRIEF.md').read()
tail = src[src.index('## The route per row'):]
tail = tail.replace('NF567', 'NF5ZZ').replace('NF566', 'NF567').replace('NF5ZZ', 'NF568').replace('HP35', 'HP36')
head = '''# NF568 (2026-12-01): naming: the CCreatureAction_PlayAnimation ctor unit (F567-4, 26 rows) and %d one-binder closures; no `no_time` verdicts

A naming agent alongside **NF566** (naming) and **HP36** (header round; only HP36 edits rebuild/include). You may not edit
`rebuild/include`. A row that needs a header change goes to FOLLOWUPS with the exact change it needs.

**Rules:** read `/home/user/FableDecomp/rebuild/candidates/manual/naming/briefs/RULES_DIGEST.md` (one page) and follow it. **Every row
takes the full gates (R521-2), the clang layout check (R484-1, in NF565-1's form for class moves) included.**

**HEAD.** FullDecomp is at %s (agree_pdb 32,631; HP35 landed, NF567 recorded). No landing is running, so you may take bases now.
- Never take a base, an `orig/` copy, a lock or a compile while the landing marker exists (last section); check before each.
- Never run git, not even read-only, and never read files under `.git/`.
- **Three agents compile on this machine (NF566, HP36, you): one heavy job at a time each.**

**Your pool:** every row gets a **probed** verdict in VERDICTS.tsv: `ported`, `held`, `header_lane` or `not_naming`, each with the
probe's evidence. `no_time` and "held: not reached" are not allowed. If you cannot reach a row, say so in NOTES and stop.

**Read first:**
- `POOL.tsv` in your folder (%d rows). Order: the PlayAnimation unit first (0x008424F0 + 25 binders), then the closure binders.
- NF567's census of the unit: `.../w22/agentNF567/evidence/census_008424f0/census.txt` (read only). It is a text grep, so 23 + 2 is a
  lower bound: re-census with llvm-nm over every landed object that references either stand-in spelling before you draft.
- **The unit:** the self respell and every binder rebind land in one run. The tracker dry run must show 0x008424F0 closing and no
  binder left on the PAV / PAVCThing spellings, or the unit is held with the census.
- **The closure binders:** each binder row is the only landed binder of a non-PDB spelling of its targets (one-binder closures from
  OPEN.tsv: split_fixable, 2 spellings, self = PDB spelling). Rebinding it to the targets' PDB selves closes each target. A rebind that
  needs a header declaration goes to `header_lane` with the exact change. Your tracker dry run must show which targets close.
- Rulings through NF567's (RN567-1..3) and HP35's (RHP35-1..4) in BRIEF_NF_BATCH.md, especially NF532-3 / NF532-4 / NF559-1,
  NF560-1 / NF561-3 (R499-2), NF561-2, RN564-2, NF565-1.
- **Every row's `// Leaf:` line must name a symbol its new object defines (llvm-nm); the lander holds a row otherwise (0x00BF7F70).**
- **Greps:** never write a grep's output into a directory the same grep searches; drop "(none)" from any `grep -F -f` list.
- **Tools:** copy NF567's `tools/` and `hptools/` (`.../w22/agentNF567/`).
- **relabel.tsv** at the top of your folder: no header row; address (8 lowercase hex), full class as module, bare method name.

**Overlap:** NF566's pool (`.../w22/agentNF566/POOL.tsv`, LOCKS.txt) and HP36's items (`.../w22/agentHP36/`) are not yours.

''' % (len(top), H, len(rows))
open(D + '/BRIEF.md', 'w').write(head + tail)
open(D + '/LOCKS.txt', 'w').write('# NF568 locks (owner NF568)\n')
print('ok', len(rows), 'rows;', len(top), 'binders;', sum(len(v) for b, v in top), 'targets')
