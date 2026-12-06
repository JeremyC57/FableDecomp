# Landing BEH13 (2026-12-06): the CThing unit, CThing::Alloc, two Clean `??_G` rows, MinionSitAtWork onto a header

| record | rows | kind |
|---|---|---|
| `..._beh13_rsU` | owner 0x004C7380 (`??2CThing@@KIPAXI_N@Z`, self unchanged; its TU now defines Create and emits Alloc), 0x004CA1D0 CThing::Create (Option S thin row; its row-local CThing model is gone) | ports; CThing.h add-only `_ALLOC_INCLASS` / `_CLASSTYPE_CTOR` / `_CREATE` |
| this (b1) | 0x004CD4D0 `?Alloc@CThing@@SIPAVCClass@@XZ`, in-class (FableWin marks it inline), Option S thin row of the owner | new row |
| `..._beh13_rsG` | 0x008FFF58 `??_GCAIStateGroup_CleanWork@@UAEPAXI@Z`, 0x008FFF18 `??_GCAIStateGroup_CleanHouse@@UAEPAXI@Z` (Ego_d, one PDB) | renames (thin rows on landed Allocs) |
| `..._beh13_rsW` | new PDB-built `engine/CAIStateGroup_MinionSitAtWork.h`; Alloc 0x0090215C repointed (object = HEAD's); ctor 0x008FF28D port; 0x008FF29F `??_GCAIStateGroup_MinionSitAtWork@@UAEPAXI@Z` (FableWin) | port / port / rename |

Coordinator checks: land_check pre PASS x3 at HEAD 6ce1e4cc15; land 7 + b1 (RELOCATION_MATCH strict, objcheck9 0 problems); tracker over the
round exactly the 3 expected moves (agree_pdb 33,444). CThing.h: the diff sits wholly inside three new `#ifdef`s that nothing in the repo
defines (the original Alloc declaration stays as the `#else` branch), and BEH13's transitive preprocess compare (87 headers, 5,005 sources)
differs only in the overlay's `__FILE__` path. Slot reader: rsG's 10 derived lines applied; rsW's two `??_E` lines are weak aliases (not applied).
- **NF532-4 (rsW):** 0x008FF28D / 0x008FF29F gain `??_G?$CIntelligentPointer@VCThing@@@@UAEPAXI@Z` (NEQ at 0x004A9710, 28 v 30). Its disassembly
  with relocations is identical to the copy landed 0x0090215C carries (`symeq.py`, sha 269c1e96a360), so the waiver applies.
- **Tool correction:** the coordinator's `comdat.py`, used for the BEH10 rsG and BEH12 rsG waivers, hashed a 16-byte associated
  debug section, not the code. Both waivers were re-proved with `coordinator/symeq.py` (llvm-objdump -d -r, addresses stripped): every copy is
  identical to a landed owner's (BEH10: 0x008FEBC5 = 0x00901F0D; BEH12: the five `CThing` copies = 0x00901F0D / 0x0090215C / 0x009021F9, the
  three `const CThing` copies = 0x00902E3B). The agents' own `comdathash.py` (DEF4 / DEF5) uses `objdump -dr` and was sound.

## Rulings on RULINGS_NEEDED.tsv
1. **rsC (0x004C9030) and its binders 0x005296B0 / 0x008385B0: held.** The CThing vftable model is short and binds made-up / QAE slot
   spellings (vtgate2 BAD), it needs a CClass.h ctor declaration, and T3 names both binders (nf374, nf437).
2. **0x00917050 / 0x009170B0** wait for their binder 0x00917130's T3 port (nf290 / nf386). Confirmed.
3. **rsW's placement-new constructing helper: accepted** as scaffolding, on the gdtor precedent: retail has the out-of-line implicit ctor at
   0x008FF28D, and the helper only makes the build emit that compiler-generated COMDAT (no retail address of its own).
- NAME_FIXES: `?NoThings@CThing@@2JA` for 0x013B8A20 (`g_thingCount`) is queued for verification (Ego_d name, address by usage).
