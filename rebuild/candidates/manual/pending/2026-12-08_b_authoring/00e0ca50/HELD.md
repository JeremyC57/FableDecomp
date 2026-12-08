# HELD (owner, 2026-12-08): 0x00E0CA50 NScript::CQ_UndeadRisingScript::CUndeadRisingFirefly::Main

**Owner decision:** "hold these with a note explaining the issue". Held until the build mode that compiles rows in retail's object
grouping and order exists (EXTRA_RULES "2026-11-24 owner decision: a build mode..."; no working form yet). B12A was told to stop work on it.

**Closest sources:** AUTH30's c0 is exact (RELOCATION_MATCH 1223) but only with a row-local inline `CScriptThing::operator=` under
`#pragma optimize("s", on)`; the best form without row pragmas is DIFFER(1221v1223) at `/d2inlT85` (B12A, `BLOCKED.md`).

**Why it cannot land:** retail's Main expands `CScriptThing::operator=` at two sites and calls it at one. c0 gets that split only through
the size-mode pragma, whose side effect is a 51-byte out-of-line `??4CScriptThing` against retail's 74-byte speed-built copy at 0x008AB980,
and the leaf calls that copy. Every speed-mode spelling gives the 74-byte copy but a different leaf (park50 COMPILER_PROFILES.tsv: 158 RTM
builds; best 1221 bytes). No landed object emits a 51-byte copy (183 row-local definers checked), and the size-pragma scaffolding rule fails
its condition 2 (the owner 0x008AB980 is speed-built), so neither debt route applies. Ego_r puts this Main in register_scripts.obj with every
quest script: the expand-two / call-one split is the object-level inline-budget class the owner assigned to object mode on 2026-11-24.

**What unblocks it:** the object-grouping build mode.
