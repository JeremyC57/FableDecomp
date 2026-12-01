import sys, os
S = sys.argv[1]
D = S + '/w22/agentHP35'
for sub in ('HEADERS', 'UNITS', 'evidence'):
    os.makedirs(D + '/' + sub, exist_ok=True)
src = open(S + '/w22/agentHP34/BRIEF.md').read()
tail = src[src.index('## Gates the earlier HP briefs omitted'):]
tail = tail.replace('HP34', 'HP35').replace('NF563\'s and NF564\'s pools and LOCKS.txt (`.../w22/agentNF563/`, `.../w22/agentNF564/`)', 'NF565\'s and NF566\'s pools and LOCKS.txt (`.../w22/agentNF565/`, `.../w22/agentNF566/`)')
tail = tail.replace('- The RN561-1 sort rows (NF563-1, waiting on a pk_all tools fix).\n', '- The RN561-1 sort rows (NF563-1; a later naming pool).\n')
head = '''# HP35 (2026-12-01): the header round, continued. Port the rows each header item unblocks, largest first.

You continue HP34's round (`.../w22/agentHP34/`: read its NOTES.md, ITEM_YIELD.tsv, RULINGS_NEEDED.tsv, FOLLOWUPS / NAME_FIXES,
evidence/ and tools; copy what you need; do not edit it). **NF565** and **NF566** (naming) also run. Only you edit `rebuild/include`.

**Rules:** read `/home/user/FableDecomp/rebuild/candidates/manual/naming/briefs/RULES_DIGEST.md` (one page) and follow it.

**HEAD.** The coordinator is landing HP34 (three headers: engine/CTCOpinionSource.h, CEngineLightingManager.h, CDriveManager.h; five
rows). Evidence and design only until the "HEAD moved" message: no tracker base, `orig/` copy, lock or screening compile before it, and
never while `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/LANDING_IN_PROGRESS` exists. Never
compile census objects under the marker either (HP34 did). Never run git, even read-only, and never read files under `.git/`.

**Method:** HP31..HP34's recipe. Headers go in `HEADERS/`, graded with `FABLE_HDR_OVERLAY` (new side only). Every header change is
add-only under a new opt-in, or a new header; a body change to an existing header needs its includers proven (RHP14-1). Pin any
static assert whose line moves (`FABLE_STATIC_ASSERT_AT`, as HP34 did in CDriveManager.h).

## Scope, in order (stop an item whose probe fails twice)
1. **F564-1 (0x00960760):** engine/CTCCreatureOpinionOfHero.h opt-in inline ResetLastOpinionReactionFrame (HP34's design in
   `.../w22/agentHP34/evidence/r2_design`), then 0x00960760 from NF564's pulled draft without its CTCBaseWorldAccess helper (RN564-1:
   the new object must define no helper or `?A0x` symbol; `llvm-nm`). Its two table deletes (0x006FEAE0, 0x006C5630) come back with it.
2. **F564-4 (0x00933250 + 0x00932990):** the CIntelligentPointer.h `operator==(const CBaseObject*, const CIntelligentPointer<T>&)`
   opt-in (NF564's overlay `ov/f4` reads 0x00933250 raw-equal), then 0x00932990's port.
3. **RHP34-2 unit (0x00834CD0 + 0x008350D0 + 0x00429A45):** 0x00429A45's self to `??_GCAnimFilterNoGroup@@UAEPAXI@Z` with its port, so
   `??_GCAnimFilterBase@@UAEPAXI@Z` has no address left; then HP34's two rows (`.../w22/agentHP34/UNITS/hp34_r1`, pulled at landing)
   with the `??_E` slot add. Prove with llvm-nm and pk that no landed emitter keeps a NEQ copy of either spelling.
4. **RHP34-1 unit (0x00A00950 + 0x00A25040 + 0x00A00940):** 0x00A00950's identity and self (`?CalcCRC@CBankStateBlock@@IAEKPAXK@Z`,
   FableWin, one PDB), 0x00A25040 onto a declaration-only CalcCRC, then 0x00A00940 with HP34's CBankStateBlock.h opt-in.
5. **RHP34-3 unit (0x00909BA0, 0x009064B0, 0x00908A20, 0x00908B50 + 0x00905FD0):** a declaration-only CCountedPointer Reset opt-in;
   0x00905FD0's self respelled in the unit if landed; every landed emitter of the PDB Reset spelling reads EQ there (`--addrs`);
   0x009064B0's two ctor spellings get the same treatment.
6. **F564-2 / F564-3 (CDiskFileWin32):** GetPosition declaration-only on the retail branch (23 includers to prove), and the 12 NEQ
   `??_GCDiskFileWin32` emitters re-formed; then 0x009CBC50 with its slot lines and 0x004016B0 (`??_G`) / 0x0099ABD0 (R527-1). The three
   plain self respells 0x00401670 / 80 / 90 are NF566's.
7. **RHP34-4 (NF562-1):** the three chunk rows 0x00AA5A60 / 0x00AC4FE0 / 0x00ABC8E0 onto their engine headers; 0x00AA7690 unchanged.
8. Then HEADER_QUEUE.tsv (`open` / `queued`), largest unblock first. **Skip the NUISystem class branch (RP-9).**
- **Write `ITEM_YIELD.tsv`:** item, rows unblocked, ported, held, and reason.

'''
open(D + '/BRIEF.md', 'w').write(head + tail)
open(D + '/LOCKS.txt', 'w').write('# HP35 locks (owner HP35)\n')
print('ok', len(head + tail))
