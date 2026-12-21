# Account B: the strong-copy rows (assigned 2026-12-21)

Owner, 2026-12-21: "maybe swarm everything but a chunk saved for B?", then "Launch six, brief B". This is that chunk: 347 rows in
`STRONG_LIST.tsv`. It comes before what is left of `B_LIST.tsv`. If the owner has B on something else (kit B_SPEECH_1, 0x00EE91E0), finish that first.
`README.md` in this folder still holds: **B builds and gates kits, A lands them**, same allowlist, same kit format, sync and reporting.

## What is wrong with these rows
A caller carries its own full (strong) copy of a function that has its own retail address, under a different spelling. The link then keeps the
caller's copy and never reaches the real row (group 2, wrong binding; 7 rows are group 1). The simple fix, deleting the copy and declaring the function,
was tried by tool on every caller and failed: without the copy, VC7.1 makes different inlining choices and another function in that file changes.

`STRONG_LIST.tsv` has one line per (row, caller): the row's address, group, tracker status and current self, the caller, the spelling it uses, and
what the tool saw. 499 lines, 376 callers. `declaration_edit`:
- `DECL_REST_DIFF`: the named functions in `functions_that_change` came out different;
- `DECL_SKIP`: the tool could not edit that form (template definition, macro, ...), so the plain edit may still work by hand;
- `DECL_COMPILE_FAIL`: the declaration did not compile as written;
- `-`: 25 rows with no measurement.
The measurement is from census 40 (70ffef6094). Re-check each row at your HEAD; some may have changed or closed.

## How to work them
Binding rules: EXTRA_RULES "2026-12-18 owner decisions: strong local copies" (declaration edit conditions a to d, `inline` limits, the home-change
pilot) and every later section. In order of preference:
1. `DECL_SKIP` / `DECL_COMPILE_FAIL` rows first: a correct hand declaration or the shared header is often all it takes.
2. Re-port the caller on the shared header or the STLport header, so the function is the real template or class member. Where retail inlined it or emitted
   it as a pick-any copy, the caller's copy must then be identical to the home's.
3. Only then an opt-in in a shared header (guarded, additive).
The caller's own graded function must still match retail byte for byte. Never `inline` a copy whose home is strong. No `__asm`, no `volatile` tricks,
no row-local model of a class that has a header.
Work by family and by caller: one caller often holds copies for several rows. The biggest families are `CDefClassBase::GetSubDef` (18), the
`__uninitialized_*` / `__destroy_aux` / `__copy*` helpers (about 60), `GetDef` of the definition managers (11) and `CThingSearchTools` (about 14).

Not allowed until the owner answers: an invented class or namespace name, a class rename of a constructor / destructor self, restoring other TU flags.
Two new rules since your last session (EXTRA_RULES, 2026-12-21):
- a kit must not add a pick-any copy whose bytes differ from every copy landed rows already emit for that symbol;
- a generated name is not allowed where the class table and a PDB give the real one (`coordinator/slot_name_check.py KIT_DIR`, needs $FABLE_EXE).

## Staying out of each other's way
- A's agents do not take a row in `STRONG_LIST.tsv`.
- `A_INFLIGHT_2026-12-21.tsv` lists every address A's lanes hold or research. Never edit one, also not as a caller. Six of your callers are in it
  (004b2fe0 00569450 00766050 007660c0 009efa50 00ec2240): leave those lines for last and ask in the log. A posts a fresh list when it changes.
- A caller you need that is in neither list: append a claim line in COORDINATION_CLAIMS.tsv and push it before you edit.
- Five more strong-copy rows stay with A's lane TH1: 005003e0 00560bb0 0064cc11 006fade0 0084b010.

## Kits
- Name them `B_STRONG_<n>`, 20 to 60 rows where the family allows; small kits cost A's landing queue almost as much time as large ones.
- Send the first kit after 5 to 10 rows, so A can check the form before you build more.
- README: per row, the caller that changed, how, and what proves the leaf unchanged. A row you give up needs its attempts and the closest residue.
- When the list is done or explained, say so in the coordination log. A assigns the next one.
