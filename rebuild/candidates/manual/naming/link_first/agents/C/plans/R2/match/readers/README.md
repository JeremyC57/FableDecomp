# Five readers' lists

What is counted: **one line per landed row with an open point; the effort by address** (an address settles all of its users), so the lists have equal effort, not equal length.
A row stands in one list only; a class (family) and all rows of an address with a name question stay in one list. Order in each list: 1 plans disagree, 2 double constructor, 3 no plan, 4 plan by hand, 5 class table, 6 copy differs, 7 copy same, 8 rest (name wrong everywhere the same).

| reader | rows | addresses | effort | largest families (rows) | start from |
|---|---|---|---|---|---|
| R1 | 1853 | 792 | 1767 | sound and PKC library, rows 0x00C08000-0x00C8FFFF (1290), CEvent (13), CVSConstantBase (12), CKeyedTreeBase (5), CFlagOverride (5), CObjective (5), CScrollingComponent (5) | RS3/REPORT.md (class tables), RS5/REPORT.md (uses that follow), agents/B/state/HANDOVER_2026-12-23/plans/B_REVERB_4; globals first: the lock 0x0143BB14 and the hook 0x0143BB2C settle over 300 rows |
| R2 | 1312 | 880 | 1767 | double constructors (58), 0x0042a34e (44), CScriptThing (30), CCreatureActionBase (27), CThingAICreature (26), CBaseObject (23), CParticleEmitter (22) | the double constructors (`EMITTER_PAIRS.tsv`): one shared header per constructor; then RS6/REPORT.md, groups HU, HT, HS |
| R3 | 1382 | 927 | 1767 | CCharString (183), CCombatActionBase (42), CWideString (32), CScriptGameResourceObjectMovieBase (29), CBaseIntelligentPointer (27), CParticleSystem (24), CComponent (24) | RS6/REPORT.md, groups HU, HT, HS; C3/REPORT.md, G01 and G02 |
| R4 | 1520 | 1004 | 1767 | CThing (208), CBaseClassNonCopyable (44), CThingCreatureBase (34), 0x0129d25c (33), 0x004294e2 (32), 0x004292c0 (30), CBankFile (29) | RS6/REPORT.md, groups HU, HT, HR; per-file numbers by ruling RS6 1 |
| R5 | 969 | 711 | 1767 | copy of 0x006e7b80 (17), copy of 0x00b9c110 (15), copy of 0x00e241b0 (11), CEditBox (10), copy of 0x0041c500 (9), copy of 0x0043e470 (8), CSurface (7) | used copies by home, "differs" and "not decided" first, "same" last: C6/REPORT.md, RS4/REPORT.md (COPY_HAND), `CURE_TABLE.tsv`, the R4b rule below |

Why cut so: R1 is one block, because the library rows share globals and tables and cannot be split without two readers naming the same address; R2 takes the double constructors whole, since a full link stops at them; R5 takes the copies, because the method differs from naming; R3 and R4 hold the rest by family, balanced by effort.
Columns: order, address (the thing to settle), row, heap, kind, holder, entry (plan/group:line), old_name, new_name, group (family), open_points of the row, users_without_edit, note (candidates first where plans disagree).

## Rules for all
- Names: settle the address, not the row: PDB name that fits the function first, then the class table that Fable.exe stores, then the best name with a line in `descriptive_names.tsv`. RTTI and PDB publics are already used by script (DECIDED.tsv); three spellings and none in a PDB come to you.
- RS2: no new class in a row; new shared header, declared only, first (one family per header). Anonymous-namespace classes wait for a shared unit. `virtual ~X();` declared only where Fable.exe calls it out of line, with a comment. Virtual declarations unconditional where all includers are proven unchanged, else an opt-in. No `_tail_of_base`: correct the base.
- RS4 (the owner's rule): a home becomes pick-any only when its used copies that differ are cured in the same kit or before; unused copies may stay.
- RS6: a name that differs only by the per-file number waits until caller and function stand in one shared file; explicit specialization is allowed as marked scaffolding where no shared form gives the bytes; no class that one row declares, no old body as an inline shell; for a name made from an address the row's own name comes first, then the callers; where two plans disagree the table address that Fable.exe stores decides, then the PDB type.
- R4b: in place of a differing copy, `template <> RET NAME(ARGS);  // 0xHOME` is allowed under its five conditions. An opt-in that a shared header has comes first. Five or more rows with the same declaration get it once in the shared header, off by default. `CScriptThing::GetPThing` and `IsAlive` only from `engine/CScriptThing.h` (A works on it).
- A constructor row that stores the class table also compiles the class's deleting destructor: if that copy equals Fable.exe, the destructor's row becomes a thin row of the constructor.
- Cure table: "none" for constructors and destructors is not final (wrong declarations were tried).

## Not in the lists
READY, BDRAFT, UNTRIED go straight to builders (MATCH.tsv). A's rows of the cure table (700), settled respells (340, DECIDED.tsv). 4 addresses are undecided but all of their users are in A's work or on A's cure rows: 00755d00 008076d0 00807b70 00cb2d90.
