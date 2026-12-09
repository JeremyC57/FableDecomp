# DEF67 hand-back (2026-12-09)

Landed: `batches/2026-12-09_landing_def67_{hover8,sdata,isstop,dsb,mtd}` (13 rows). Agent files: AGENT_NOTES.md (incl. twelve queue lines
struck as stale), AGENT_DEBT / HELD / FLAGS / RULINGS_NEEDED.

Rulings (coordinator): RN67-1 (a T3 line about another row's binder is set aside for a self-only respell and restored; isstop record),
RN67-2 (a vtgate2 BAD that HEAD's object already has does not block a run that makes nothing worse; mtd record). The `??_E` slot alias line
is not added beside a `??_G` self without a precedent: left out.

Open, for the next agent (DEF68): `staged/mtdb` (0x009D8630 MarkAsDead, 0x009D85F0 `??_GMicroThreadInfo@MicroThread@@MAEPAXI@Z`: thin rows on
the landed 0x009D8710 unit, bytes checked by hand only); 0x0093D720 OnReadyToAttack (plan in AGENT_DEBT.tsv); the other beh lines
(0x0090082B / 0x0090088F / 0x009007C7, 0x00C26240, 0x00934100 / 0x008138E0); 0x0091CDC0 label check; scope 3 (CCrimeSet rows) and scope 4
(0x0055FC90, 0x0070A570, 0x00519F50) not started. 0x00698840 stays held on T3 nf300. The binders in 0x0093C4E0 / 0x0094FEB0 still spell
made-up IsStopping names (they need the flat-header change, T3 nf295).
