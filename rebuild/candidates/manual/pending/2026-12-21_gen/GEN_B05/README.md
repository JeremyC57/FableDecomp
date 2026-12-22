# GEN_B05: 3 generated link-only stand-in names (`<stem>_<addr>`) for addresses with no name evidence; each was one of many rows sharing a stand-in spelling

GEN3 batch of the generated-names tool, the pattern of GEN_PILOT_2 (landed 01082ec962) (owner 2026-12-21: "Allow generated names"; EXTRA_RULES "generated link-only stand-in names for addresses with no name evidence", the 2026-12-21 amendment, rulings 35870614a5 Q1-Q4 and "a callee can fix T"). Rows re-classified at HEAD after the last census refresh (46e2421718, census refresh 41), before the build; stems from the main-reviewed body-hash table. Built with `gen_kit2.py` (GEN2 / GEN3 scratch tool) over `respell_batch.py prep / build` at 841bb3968d.

**Problem.** Each self was a stand-in spelling shared by many rows at different addresses (link-first group 1 collision: LNK2005, or callers bound to another body). RP1 found no name evidence for any of these addresses (recipe R9: no PDB set, symbol map, RTTI, string or SDK name), and none has a landed binder of its spelling. GEN2 step 1 compared every body (masked, catalog size, callees checked) with every Ego_r / FableWin function and every named retail row: rows whose body is a known template member X<T>::m with T not determinable take the member as stem and basis `generated:link-only:template=X::m` (several keys: all listed, `*` = descriptive-only); rows where a caller, binder, typed member, same-instance run or a callee whose landed source names the instance fixes T went to the agent list; deleting destructors are held.

**Edit.** Identifier tokens of code only (never comments or strings): the free / C function name, or the member name (the class token, a pre-existing stand-in, is kept: renaming it would move other symbols), becomes `<stem>_<addr>`. Stems come from the main-reviewed FAMILY_STEMS.tsv, keyed on (family, masked-body hash, size): behavioural stems for bodies with no template match, the member name for template-member bodies. Each row source gets the `// Leaf:` of the new self and a `// Name:` note (insufficient naming evidence, generated link-only); tests that spell the old identifier are respelt the same way.

**Proof.** Per row, before the kit: HEAD and new text compiled at the row path with the catalog flags; the symbol diff is exactly old self -> new self, and objeq_rename PASSes on the whole object (GEN1 step 3 probe: byte-identical for every symbol shape). respell_batch then proves each row again (objeq_rename, RENAME.tsv).

**Rows (3).** Shapes: member:T 3.

- 0x008EBE80 `?Init@T@@QAEPAU1@H@Z` -> `?Construct_008ebe80@T@@QAEPAU1@H@Z` (member:T; family `Construct`)
- 0x009FD130 `?Set@T@@QAEXD@Z` -> `?SetCharMember_009fd130@T@@QAEXD@Z` (member:T; family `SetCharMember`)
- 0x00A8DEE0 `?Hook@T@@QAEXH@Z` -> `?DoNothing_00a8dee0@T@@QAEXH@Z` (member:T; family `DoNothing`)

**Families.** `?Hook@T@@QAEXH@Z` x1; `?Init@T@@QAEPAU1@H@Z` x1; `?Set@T@@QAEXD@Z` x1. Each family keeps its other definers; this kit reads "definers reduced", not "cleared".

**Names.** DESCRIPTIVE.tsv adds one line per row, basis `generated:link-only` (template rows: `generated:link-only:template=...`) (the tracker counts these as `generated_linkonly`, apart from proven and hand descriptive names, eda20beeb4). No spelling is in a PDB name set or the symbol map; tier A / C names always win and replace these when evidence turns up.

**Moves.** EXPECTED_MOVES.tsv: 3 rows -> generated_linkonly (predicted, and checked with the tracker on the worktree with the kit's lines applied).



**Left.** 1 (LEFT.tsv; GEN_LEFT.tsv has the generator's own refusals).

## Landing
- Queue subject: `land: 3 generated link-only stand-in names (<stem>_<addr>) for addresses with no name evidence, each one of a shared stand-in spelling (Construct, DoNothing, SetCharMember), 3 rows, 3 tracker moves to generated_linkonly (GEN kit GEN_B05)`
- Body: `Owner 2026-12-21 "Allow generated names": rows with no name evidence (RP1 R9) that shared one stand-in spelling each take <stem>_<addr>, the stem from the reviewed FAMILY_STEMS.tsv. Identifier-only edits (function or member name), objeq_rename PASS per row on the whole object; descriptive_names basis generated:link-only; the tracker counts them as generated_linkonly. Built at 841bb3968d.`
