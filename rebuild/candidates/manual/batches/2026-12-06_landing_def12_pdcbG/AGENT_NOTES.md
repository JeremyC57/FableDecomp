# Agent DEF12 (2026-12-06): the def lane after DEF11 (worktree $S/w23/wt_DEF12, HEAD f1e75861cb)

## Status (kept current)
| folder | rows | state |
|---|---|---|
| runs/tbd | 0x006772D0 ??0CThingBaseDef@@QAE@XZ (PORT onto engine/CThingBaseDef.h; new add-only CThingComponentSet.h _ENTRIES + CSmallVector.h _SCHAR_SIZE) | READY: RM PASS strict, HEAD test PASS, pk 0 NEQ, relsym 0, vtgate 0 unbound, hdrcheck2 =same, transitive includers 1,440 + 3 rows identical, tracker no move, land_check pre stops only at the claim; lcrest PASS |
| runs/pdcbG | 0x004303F0 ??_GCParentDefClassBase thin row + ??1 debt ports 0x00430430 / 0x00431DF0 (+ CFrontEndDef.h _CTOR_DECL) | READY (RULINGS 2-4 to note): RM PASS strict x3, pk 0 new variant, relsym 0, vtgate 0, census ??_G all retail (29), ??1 0x00430300's except 0x0067C4D0 / 0x00679560 (held); tracker = EXPECTED_MOVES (2); land_check pre to the claim; lcrest PASS (REL=route4-identity) |
| runs/blur | 0x0067C4D0 CBlurredAttitudesDef ctor port | HELD: attempt A relsym UNDEF (as owner), attempt B 2 new NEQ (RULINGS 1) |
| runs/orm | 0x00679560 COpinionReactionManagerDef ctor port | HELD: HEADER_REQUESTS 1 (CReactionFrequencyTraitsArray.h) + 2 unmatched _M_erase map COMDAT NEQ (census not run) |

**Landing order:** tbd (HEADERS/ first) -> pdcbG (HEADERS/ CFrontEndDef.h, relabel.tsv, TABLE_CHANGES, rows; --release-t3 route4-identity) -> blur / orm once ruled / granted.
**Not run (context):** PRIORITY def13 respells 0x00434110 / 0x006314B0 / 0x00631510; 0x00746EB0 + 0x0062AA70 / 0x0062AB00; 0x0062CBB0; 0x00404C70 + DXUT ImeUi
0x00CB48A0 / 0x00CB3570; 0x0062A180; 0x013B8A98 / 0x013B8AAC; the R1 follow-up; the PRIORITY def12 family line 0x01230BA0 (HELD.tsv).
I ran no git command and wrote only under $A.

## Recipe: 0x006772D0 (runs/tbd)
Defines: CCHARSTRING, CDEFSTRINGTABLE, DEF_CLASS_BASE, CPARENTDEFCLASSBASE, DEF_CLASS_BASE_CTORS, CVECTORMAP_CTOR, CTHINGBASEDEF,
CTHINGBASEDEF_COMPONENTS, CTHINGCOMPONENTSET_ENTRIES (new), CTHINGBASEDEF_CTOR_DECL, _DEFAULTSCRIPT, _HP29_DECLS, CTHINGCREATUREDEF_TRANSFER_PASS24,
CTHINGBASEDEF_DEF_OVERRIDES; includes fable_string.h, CDefString.h, CVectorMap.h, then FABLE_PDCB_TYPED_MEMBERS + CThingBaseDef.h. Body = HEAD's
initialiser list unchanged.
Header opt-ins (HEADERS/, add-only):
- engine/CSmallVector.h FABLE_RETAIL_CSMALLVECTOR_SCHAR_SIZE: Size `signed char` (Ego_r.pdb: every N=8 instantiation schar, N=32 int). TU-wide
  macro (no helper template: a made-up traits name would be needed); marker FABLE_CSMALLVECTOR_SCHAR_SIZE_APPLIED for the include-order guard.
- engine/CThingComponentSet.h FABLE_RETAIL_CTHINGCOMPONENTSET_ENTRIES: Entries typed CSmallVector<CEntry,8>; nested CEntry complete (Ego_r members
  Name / DriverType / Override, packed sizeof 9, two user-declared ctors declared only: avoids C4150 from ~CSmallVector's delete[]); CThingComponentSet
  ctor implicit (both PDBs compiler-generated). Entries kept public for the existing offsetof assert (PDB: private). #error if CSmallVector.h came
  first without the schar macro.
- CThingBaseDef.h: no edit (existing opt-ins suffice).

## Notes
- PDB class dumps: $S/w23/agentBEH/pdbq/{Ego_r,FableWin}_types.txt (grep the LF_CLASS line, then its field list).
- gen/ = DEF11's set retargeted to DEF12 (agentDEF12, wt_DEF12, DEF12_ prefixes).
- gen/ppinc_all.sh <header>: TRANSITIVE includer proof over rebuild/src + rebuild/tests (closure over rebuild/include), xargs -P 4.
- gen/census.sh: the NF532-4 ??_G / ??1 census (list in x/census_list.txt with run rows substituted); `export A S` for the xargs subshells.
- gen/cl1h.sh = cl1.sh with HOV=<overlay> (test an opt-in outside the shipped overlay without touching $A/HEADERS).
- Implicit-ctor COMDAT rows (PDB: compiler-generated default ctor) still need the ctor declared to be defined in a row (R1 "if possible").
- 0x0067C4D0: ??_GCBlurredAttitudesDef inlines ~CBlurredAttitudesDef only when the TU also instantiates vector<CBlurredAttitudesDef>::resize (owner form).
- 0x00679560: CReactionFrequencyTraitsArray ctor loop index must be unsigned (`jb`); the map _Rb_tree clear / _M_erase COMDATs appear once the class has a declared dtor.
