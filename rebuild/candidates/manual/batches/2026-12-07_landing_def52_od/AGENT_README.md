# runs/od (DEF52): the SLONG / State / ULONG inline-dtor opt-ins in 13 out-of-line definers (Q50-2 precondition, no binding)

Rows (13): 0x00549B20 0x0054B4B0 0x00577AC0 0x005A6CA1 0x00626110 0x00626750 0x00627BE0 0x00628000 0x0058807D 0x005C574E 0x005C5F11
0x00601310 0x006096E0. No tracker move, no table line, no relabel, no T3 line, no header change. Leaves unchanged.

## What changes
Each row already models the classes through the shared engine/NUISystem_CActionParam{SLONG,State,ULONG}.h; it now also defines the existing
opt-in (FABLE_RETAIL_CACTIONPARAMSLONG_INLINE_DTOR_PASS27 / _STATE_INLINE_DTOR / _ULONG_INLINE_DTOR; both PDBs: user-declared public virtual
dtors), one `#define` line per class. The TU's out-of-line `??_G` copies (`call ??1...`) become the inline body:
- /Os TUs (0x0058807D, 0x005C574E, 0x005C5F11): the /Os body, EQ at 0x0047CEBD / 0x0041C8C5 under the simulated binding (3 NEQ -> EQ, one per object; 0 EQ -> NEQ).
- /O2 TUs: the /O2 inline shape 47f4026e5097 (one shape; Q51-4 condition 1 holds for 6 SLONG + 2 ULONG copies, not for 0x00627BE0 / 0x00628000:
  held/bind/BLOCKERS.txt).
0x0056AD40 and 0x0058578B were built and gated in this run but are held (held/od_t3/): T3 nf383 (0x0056AD40: "opt into
..._RELEASEDATA_DECL_ONLY when next touched") and nf391 (0x0058578B, identity of its list-iterator copies) name them.

## Gates (evidence/: the 13 rows; the 2 held rows' grade / pk / vtgate lines are in held/od_t3/evidence/)
- Grades: 13/13 RELOCATION_MATCH PASS non-strict HEAD and new; strict 12 PASS + 0x0058807D HEADER_POLICY (local CThingPlayerCreature) at HEAD
  and new alike (R57-3 parity: one #define added, the local model untouched).
- relsym: the same 10 problems as HEAD (0x005C574E / 0x005C5F11 anonymous-namespace CCharString constants; only the `?A0x` hash differs).
- ppcheck 15/15 same (13 kept). pk_all v HEAD: counts identical in every object; with the four spellings simulated, 0 EQ -> NEQ, NEQ -> EQ only the
  /Os ??_G copies (PK_BINDING_SIM.txt).
- vtgate2 / stock vtmi: 0 new BAD lines; 0x0058807D / 0x005C574E / 0x005C5F11 go GATE2 BAD -> OK; the rest keep the pre-existing
  family BADs.
- R52-1 (linked before the split, 15 objects): 6 LNK2005 in both orders, the same 6 at HEAD (0x00627BE0 / 0x00628000 and 0x00626110 / 0x00626750 embed shared
  CTCQuickAccessMenu bodies).
- Tracker (eb + oc + bp + od stacked): only eb's move. Witness: 20/20 table lines reproduced on the 13 rows.
- Stock land_check pre (13 rows): screen OK (payload 360 KB), stops at the claim line; lcrest PASS.
