# BEH60 run rK1 (land_scripted): CAIStateGroup_MinionKidGroupTag slots 5 and 11 to their PDB spellings (unblocks nK1 0x00901FFD)
| address | old self | new self (Ego_r + FableWin) | retail references |
|---|---|---|---|
| 0x00934100 | ?IsStillValid@CAIStateGroup_MinionKidGroupTag_Methods@@QAEHXZ (made-up stand-in class, int) | ?IsStillValid@CAIStateGroup_MinionKidGroupTag@@UBE_NXZ | 1 vftable dword (0x0128B35C slot 5, 0x0128B370) |
| 0x00934920 | ?IsRunnable@CAIStateGroup_MinionKidGroupTag@@QAE_NXZ (made-up access) | ?IsRunnable@CAIStateGroup_MinionKidGroupTag@@UAE_NXZ | 1 vftable dword (slot 11, 0x0128B388) |
- 0x00934100 moves from the flat header to the header's retail branch (FABLE_RETAIL_CAISTATEGROUP_MINIONKIDGROUPTAG over the polymorphic CAIStateGroupBase with
  _MEMBERS) and a new add-only opt-in FABLE_RETAIL_CAISTATEGROUP_MINIONKIDGROUPTAG_VIRTUAL_MODEL (public virtual IsStillValid() const, InitStateGroup; nested in
  _ONREPLACE). The PDB bool return reproduces retail's `mov eax,1 / xor eax,eax` when the `&&` is returned as an expression (precedent 0x00931200 / 0x00692EC0);
  that retires the NF317 Q4 skip (T3 nf319 / nf321: "the PDB bool return grades DIFFER").
- 0x00934920: narrow respell (R57-3). The row-local class declares IsRunnable virtual; its row-local base already has the vptr, so no member moves.
- Both objects are byte- and relocation-identical to HEAD's but for the self (rsone objsec ALL_EQ). Callee 0x008138E0 keeps its HEAD binding
  ?CheckValid@CTCCreatureGroupTag@@QAEHXZ (made-up; NAME_FIXES open line, not touched: narrow).
- Header: engine/CAIStateGroup_MinionKidGroupTag.h (HEADERS/), add-only: the VIRTUAL_MODEL block, and GetName / Alloc under the existing
  FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC at the retail-branch class top (the AvoidRegionExit header's form). hdrcheck2: default and every macro =same;
  includer proof 6 / 6 SAME (incl. 0x0121F86F, 0x008FD433). Static asserts were already AT-pinned; none moved.
- Census: the old spellings are only in self_symbols.tsv and row 0x00934920 itself. Retail callers: none (only the two vftable dwords). TABLE_CHANGES: none.
- T3: nf319 and nf321 (both 0x00934100, "skipped-port ... PDB bool return grades DIFFER") are resolved by exact content: retire them (T3_PULL.tsv).
## Gates
- Link test for the stand-ins kept (logs/LINK_R52.txt): the respelt 0x00934100 / 0x00934920 objects with nK1's 0x00901FFD, VC7.1 link.exe: 0 LNK2005.
- vland --recheck-landed, strict leaf: RELOCATION_MATCH + PASS 2 / 2. Strict headers: HEADER_POLICY on both, as HEAD (0x00934100's row-local CTCCreatureGroupTag
  and 0x00934920's row-local classes, both unchanged from HEAD). logs/vland_new_strict.log.
- pk_all: 0x00934100 no copies; 0x00934920 NEQ 2 (stand-ins 0x00935040, 0x0090E090), the same 2 NEQ at HEAD (land_check pk_head). vtgate2: GATE2 OK.
- Tracker: 2 moves rtti_identified -> agree_pdb. Witness with nK1 (logs/sim_K1): 3 / 3 RELOCATION_MATCH, 0 rows miss a pair, control 5 / 5 reproduced.
- land_check pre: the no-claim copy with T3PORT="00934100:nf319 00934100:nf321" PASSES (logs/land_check_pre_noclaim.log); the stock one (no shim on PATH)
  stops at the claim line (logs/land_check_pre.log).
