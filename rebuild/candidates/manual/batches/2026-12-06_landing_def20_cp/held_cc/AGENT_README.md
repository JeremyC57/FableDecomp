# runs/cc (agent DEF20, 2026-12-06): PRIORITY def21 item 2, the CComponent ctor / dtor rows onto NUISystem_CComponent.h -- HELD (ruling)

ONE UNIT (one header): 0x00532D90 ~CComponent, 0x005334A0 CComponent(long), 0x00533720 CComponent(const CComponent&). Selves unchanged (Ego_r +
FableWin spellings); the row-local models (VPAD placeholder virtuals `?p000110..` / `?p201` / `?p4` / `?p50` / `?p600001` / `?p701` / `?p710` /
`?p211@CComponent`, local CRetailTree / CRetailList / CCountedVector STLport stand-ins, made-up slot names and enumerators) are gone.

Header (HEADERS/engine/NUISystem_CComponent.h, unified diff HEADERS/NUISystem_CComponent.h.diff; in DEF20's set, not in BRIEF_BEH24's): add-only
opt-ins FABLE_RETAIL_NUISYSTEM_CCOMPONENT_STATES (States typed as Ego_r's STLport map, same 12 bytes), _GETDATAFROMDEF (Ego_r + FableWin
?GetDataFromDef@CComponent@NUISystem@@QAEXXZ, declaration), _COPY_CTOR (Ego_r + FableWin ??0CComponent@NUISystem@@QAE@ABV01@@Z, declaration),
FABLE_RETAIL_NUISYSTEM_CUIINTERFACE_INLINE_DTOR (inline ~CUIInterface, FableWin ??1CUIInterface; Update / Draw pure under it: retail
vftable 0x01246044 slots 1-2 are _purecall, no PDB has CUIInterface::Update / Draw). Static-assert pins unchanged (pinned ids).
hdrcheck2: default=same, every pre-existing macro =same (evidence/hdrcheck2.txt); 736 landed includers (src + tests) preprocess identically (0 differing).

Checks: strict vland RELOCATION_MATCH PASS x3 (HEAD strict rejects all three: SHARED_HEADER_AVAILABLE); bodies equal instruction for instruction
(cmpfull with displacements); relsym 0; tests PASS (host models; made-up names respelt). ??_7 slots read by hand from the dtor object (MI, mivt.py,
evidence/mivt_dtor.txt): primary 134 slots = 30 self + 88 bound + 7 NEW (HAND_TABLE_CHANGES.tsv, witness 0x00532D90) + 9 CONFLICT
(respell targets: 0x00531EC0 Update QAE, 0x00530F30 / 0x00531000 held, 0x0052E9C0 = runs/cp, 0x0052E710 ChangeState `?ChangeState@CComponent@@QAEXH@Z`,
0x0052E840 ProcessChangeState QAE, 0x0052F140 `?RemoveChild@CComponent@@QAEXH@Z` is slot 89 FakeChildDying (NAME_FIXES), 0x0052EEC0, 0x00531BA0);
CObserver / CActionParam subtables all agree. The witness pass's 129 placeholder lines from 0x00532D90 are replaced by these.
TABLE_CHANGES: delete the three row-local `_M_erase_out@?$CRetailTree` binders (only 0x00532D90 emitted them).
EXPECTED_MOVES: one (0x0052F340 HasState, new record -> agree_pdb), measured with the HAND lines; the three rows stay agree_pdb.

## Why HELD (RULINGS_NEEDED line 1)
The CComponent TU is /O2 (its body proves it); the shared STLport bodies it instantiates emit COMDAT copies whose retail definers at 0x0042xxxx
are /Os copies from another TU (the landed /Os CList row 0x0053B321 emits EQ copies of clear / ~_Rb_tree / ~_List_base). pk (evidence/PK.txt,
pk_new_*.tsv): 10 distinct gained NEQ symbols. symeq census over 25 landed objects (evidence/SYMEQ_census.txt): 6 are identical to copies landed
rows already emit (0x00531EC0, 0x00531E90, 0x00546320, 0x0055FEC0, 0x00563920, 0x00601310, 0x006096E0, 0x00626750): ??0 / ??1 / clear of
_List_base<CComponent*>, ??0CDeletion, ~CCountedPointer<CAction>, ~CCountedPointer<CComponent>. 4 are new to the build, all from typing States:
map<unsigned long,CUIState> ??0 map (0x0042BF35), ~_Rb_tree (0x0042B755), clear (0x0042ABE1) and _M_erase (0x0042A1B6, 51 v 45 bytes,
LEAF-CALLED: retail's copy is the /Os form `push [esi+0Ch]` / `pop ecx`). _M_erase must stay visible: with FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
the dtor body changes (74 diff lines). 0x0042A1B6's landed self is a made-up `?BuildTreeArray@Tree@@QAEXPAUNode@@@Z` (LTextBinTree module), hence the
RELOC_NAME WARN; NAME_FIXES.tsv proposes the STLport spelling.
Land as is (debt) once ruled; the unit is otherwise ready (land_check rest PASS, stale 0).

## Additions (after the advisor review)
- The two constructors do NOT define FABLE_RETAIL_COBSERVER_DESTRUCTOR (CObserver() is out of line there): same bodies, same pk, and no
  ??_7CObserver / ??_GCObserver is emitted by them. Regraded: strict RELOCATION_MATCH PASS x3, relsym 0 (evidence/grade_new_st.txt).
- vtgate2 (evidence/VTGATE2.txt): ??_7CUIInterface OK (??_G bytes EQ, 31); ??_7CActionParam BAD x3 (??_ECActionParam bytes NEQ to 0x0041C88F,
  the header's inline ~CActionParam; HEAD's three objects emit the same table, its bound line `??_7CActionParam@NUISystem@@6B@` -> 0x0122F83C has
  witness 0x005334A0 today); ??_7CObserver BAD on the dtor only (??_GCObserver NEQ to 0x0052E2F0: the inline ~CObserver the dtor needs; HEAD's
  dtor model also had an inline CObserver dtor). The MI ??_7CComponent tables: by hand, mivt.py, as above (same counts for all three objects).
- Census flags: rows with catalog flags were rebuilt with them (0x00531EC0 `/Gr`, 0x00626750 `/d2inlT59`); the same symbols stay identical.
  24 landed objects in the census (0x00540980 failed to build).
- HAND targets: six of the seven have a landed row whose `// Leaf:` is the slot symbol (no self_symbols line); 0x0052F340 HasState has no
  landed row and no manifest row (catalog only), hence its new tracker record.
- HEAD pk (0 NEQ for all three) is from the first grade and land_check's stale stage; the HEAD objects were cleaned afterwards (no pk_head files).
- EXPECTED_MOVES was measured on worktree HEAD without runs/cp applied.
