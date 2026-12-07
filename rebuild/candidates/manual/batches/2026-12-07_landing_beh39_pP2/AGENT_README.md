# runs/pP2 (agent BEH39, 2026-12-07): pool Alloc 0x008FFE58 CAIStateGroup_ThrowLogsOnFire::Alloc (new row) + two add-only header opt-ins -- READY (batch form: `batches/p2/`)

| address | change | grade |
|---|---|---|
| 0x008FFE58 | `?Alloc@CAIStateGroup_ThrowLogsOnFire@@SIPAVCAIStateGroupBase@@XZ` (Ego_r 0x0091D0F0 + FableWin 0x02B12C89): 0x1C, inline R1 implicit ctor (`call ??0CAIStateGroup_MoveGoodsBase 0x008FDA5D`, vftable 0x012899C4) | RELOCATION_MATCH PASS, strict headers + strict leaf |

- Why now: BEH8's hold (slot 11 0x00917110 stand-in) is gone (respelt since); the only non-agree slot left is slot 1 0x008FCEC0 Initialise, whose self is the PDB spelling (split by made-up binders only).
- Headers (BEH set, add-only; HEADERS/): CAIStateGroup_ThrowLogsOnFire.h `_R1_DECLS` (the VIRTUAL_MODEL branch lacked the Alloc declaration); CAIStateGroup_MoveGoodsBase.h `_ALLOC_DECLS`:
  (1) the base ctor declared: without it VC synthesises and inlines an implicit MoveGoodsBase ctor and the call relocates to `??0CAIStateGroupBase@@QAE@XZ` (RELOC_CONFLICT WARN);
  the landed body 0x008FDA5D sets PickUpGoodsActionID = -1 and DroppingGoods = false, which only a user-declared ctor does (both PDBs name it); (2) Cleanup public:
  the default branch declares it `protected` (MAE), while both PDBs and the landed self 0x009162F0 are `UAEXXZ` (vtgate2 BAD at slot 9 of both tables without it; the header's own
  comment already says "public virtual OnActivate / Cleanup").
- Gates: vland no WARN / no RELOC_IDENTITY; relocation-symbol check OK (operator new, MoveGoodsBase ctor, own vftable: existing binding lines); vtgate2 GATE2 OK (MoveGoodsBase and
  ThrowLogsOnFire tables); pk_all EQ=2 NEQ=0; ppcheck 0 ctor declarations (R1); hdrcheck2 `=same` for default and every pre-existing macro; includer proof 9/9 SAME.
- New row: NEWFILES.tsv; land_check pre n/a (no orig/); EXPECTED_MOVES none, inferred (not simulated): agree_pdb by binding already and the self equals the bound spelling; trksim2 did not register the new row (landed stayed n in its shadow).
- Derived `??_E` slot lines: not derived (slotderive / slotscreen not run; the emitted tables' slot 0 is `??_E<Class>`, which vtgate2 compared as ??_G bytes EQ); any such line would be a derived `??_E` line, never applied.
- Base check: every header these rows include is unchanged in /home/user/FableDecomp (read-only cmp); no pool row is landed in main.
