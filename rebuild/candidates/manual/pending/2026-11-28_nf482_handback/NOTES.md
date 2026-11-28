# NF482 notes (2026-11-28): T1 class-port route

## Reading
Read in full: BRIEF.md, BRIEF_NF_BATCH.md (all rulings to R481-6 / NF480 round 2), the 2026-11-28 resume plan, HANDOFF 2026-11-25..28
blocks, landing READMEs nf319 / nf322 / nf329_b1 / nf329_b3. Read selectively (context budget): docs/pipeline/GOTCHAS.md (keyword pass over
equiv_check / __FILE__ / vftable / opt-in / ??_7 / one path / TMPDIR / planted / class model, plus lines 527-590 in full) and EXTRA_RULES.md
(naming rules 2026-10-28, stand-in names, made-up / best-guess / Ego_d, quarantine, 2026-11-27 AUTH30). The HANDOFF 2026-11-24 block was
not read.

## Step 1: merge and re-rank (tools/classrank482.py)
- Inputs: NF480 skipped-port / re-scope / not-located lines (370), NF481 skipped-port lines (945), COORD_NEXT_ROUND (110) = 1,425 lines.
- Fresh tracker at HEAD (work/tracker, agree_pdb 31,044, T1 1,742). Fixed-at-HEAD filter: 0 of 1,425 dropped. Control: of the 30 lines
  NF480 / NF481 marked `done`, 24 drop; 6 stay open in the tracker because their table line still names the moved witness (stale witness,
  e.g. SetPItem QAEXPAX at 0x006e1080) - the filter works.
- Expansion: +193 further open non-PDB spellings of the same targets (source `OPEN`), so a class port can flip its targets.
- Stay-off column: NF481 batch rows, the standing held rows, Codex RESERVED pass 28-31, other owners' locks (39 lines).
- ENTRIES.tsv: 1,618 lines; CLASS_RANK482.tsv: 608 classes (bracket-aware scope parser; `<global>` = free functions / data).
  Top: CDefClassBase 99, CCharString 68, <global> 37, CScriptThing 32, NInventory::CTCInventoryBase 26, CThingSearchTools 20,
  CAIStateGroupBase 19, CBaseIntelligentPointer 18, std 15, CThing 15.

## Step 2: pilot NInventory::CTCInventoryBase -> batch c1 (6 rows, ready)
- Route B (RULINGS R482-1): the row's global stand-in base model is replaced by engine/NInventory_CTCInventoryBase.h under its LANDED
  `_VTABLE` opt-in (87 landed definers; define set of landed 0x004E7D62); the derived local model derives from NInventory::CTCInventoryBase
  and is re-padded from 0x130. No header change, so no equiv_check (nothing to plant). 0x005f6b47 also takes the landed
  `_ONINITIALACTIVATE` opt-in (the _VTABLE model lacks the slot-6 override; first try bound CTCBase::OnInitialActivate, objgate caught it).
- Rows: 0x00581a3b 0x00581a54 0x00581b01 (CTCInventory), 0x0056e5ec 0x0056e60f (CTCInventoryExperience), 0x005f6b47
  (CTCInventoryAbilities). Generator: tools/port_inv482.py (per-row SPEC). Tests unchanged (self-contained models).
- Gates (all 6): precheck (clang) of HEAD row, new row, test, definers; vland HEAD v new at one path, RELOCATION_MATCH PASS both;
  objgate ALL_EQ under exactly the intended renames (callee UND rename + self DEF flip QAE -> UAE, R482-2), `.drectve` equal;
  name_gate NO_WORSE (same SHARED_HEADER_AVAILABLE warn for the derived class as HEAD); pk no NEQ; /FORCE link HEAD 0 -> new 0
  duplicates, NEW_UNRESOLVED 0, the 6 stand-ins resolved; planted duplicate control fires (0 -> 1, evidence/link_control.txt); xrcheck:
  every new callee resolves to its retail target.
- Table (ref_scan rule): 6 deletes (census NONE over 62 compiled HEAD objects of every landed row naming method + class), 3 adds (three
  PDB spellings had no line). Self census: no landed object binds the old QAE selves.
- Tracker dry run (sandbox482.py, table + rows + SELF_SYMBOLS applied): agree_pdb 31,044 -> 31,054 (+10), T1 1,742 -> 1,738; targets
  0x005bc638 / 649 / 68f / 692 T1 -> agree_pdb, selves 0x00581a3b / 54 / 0x00581b01 / 0x0056e5ec / 0x0056e60f / 0x005f6b47
  agree_unverified -> agree_pdb; 0x005bc65c / 0x005bd1eb lose one spelling each. No other address changes (evidence/TRACKER_EFFECT.tsv).
- T3: nf303 lines 0x005BC638 / 649 / 68F / 692 close; nf302 0x005BC65C / 0x005BD1EB narrow (evidence/T3_RESOLVES.tsv).

## Not done / where to resume
- CTCInventoryBase: 17 more lines (STATUS notes; notes marked `[by sibling shape, row not opened]` are inferred from an opened sibling):
  5 PDef rows are ordinary ports next round (the base's landed _PDEF opt-in + engine/CInventoryDef.h's retail-layout FULL / TRANSFER
  branch, ExperienceSpendTimeOffset +0x554; a draft ruling R482-3 asking for a new retail-layout model was withdrawn after checking the
  header); 8 OnCreate + 2 _Map rows
  pull the CThing / def / CTCBase chain (R482-5); 2 GetInventoryText (const + K->J retype); 1 body stand-in; 3 ctor / vftable lines (R480-2).
- NUISystem family: not started; the lines are emitted sub-vftables (R482-4). CModeStandBase family: checked, needs the CThing chain +
  engine/CTCCreatureModeManager.h (29-define landed sibling set); not started.
- Only one batch is ready: the stop rule fired on context, not on 3 batches.

## Repo-write check (read-only)
- runpair480 runs vland from work/rsroot (symlinks into the repo, --recheck-landed only). A stray `D:\Documents\FableTLC/rebuild/build/
  landverify` (empty dirs) appeared in MY folder at 22:38 (cwd-relative path of a gate step run from the agent folder). Checked: nothing
  under the repo's `D:\Documents\FableTLC` and no `tools/**/*.pyc` is newer than BRIEF.md; the only newer repo file under rebuild/ is
  COORDINATION_CLAIMS.tsv at 22:24:46 (the coordinator's NF482 claim, before my first command). Nothing was written into the repo.

## Refused / slips
- One refused command: a `head ... > /tmp/x` redirect (outside my folder) was denied by the auto-mode check; nothing was written.
