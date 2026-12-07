# BEH61 run nC1 (batch form, R56-2): new tier-1 0x00CD4A60 NScript::CalextestData::Alloc (lands AFTER rC1)
| address | self (Ego_r + FableWin) | size | inlined ctor | vftable |
|---|---|---|---|---|
| 0x00CD4A60 | ?Alloc@CalextestData@NScript@@SIPAVCScriptDataBase@@XZ | 4 | implicit: ??0CBaseClassNonCopyable@@IAE@XZ 0x0099A2F0 + vptr | 0x012C2718 (no RTTI) |
- Form: the shared engine/CalextestData.h unchanged (Alloc, OnPersist, Init already declared); FABLE_RETAIL_NSCRIPT_DATA_CTOR left undefined so the ctor inlines
  (its out-of-line COMDAT is the landed 0x00CD4620, which defines the macro). No header edit.
## Gates
- vland strict headers + strict leaf: RELOCATION_MATCH + PASS, no WARN. relocsym2 OK (operator new, ??0CBaseClassNonCopyable@@IAE@XZ, the vftable); objcheck9 bad 0 of 1.
- vftables have no RTTI, so the gate is vtnortti (R56-1): with rC1 applied (logs/vtnortti.txt) every slot of ??_7CalextestData@NScript@@6B@ (0x012C2718) and
  ??_7CScriptDataBase@@6B@ (0x012C270C) is OK. The only remark is RETAIL_LONGER, and each next dword starts another bound vftable: 0x012C2718 (CalextestData) after
  CScriptDataBase's, and 0x012C2724 (??_7CEmptyData@NScript@@6B@) after CalextestData's. R56-1 says that is not a failure. At HEAD slots 1 / 2 are BAD (logs/vtnortti_head.txt):
  the rC1 spellings. vtgate2 prints "retail vftable not found" for both (no RTTI), as for every NScript data class.
- pk_all: EQ 0, NEQ 0, NOADDR 5.
- Tracker + witness on HEAD + rC1 + nC1 (work/sim_C1): moves = rC1's 2 only; 3 / 3 graded; 0 rows miss a pair; 0 derived slot lines.
- Link (evidence/LINK_R52.txt): LNK2005 ??0CalextestData@NScript@@QAE@XZ against the landed out-of-line 0x00CD4620 object, in both link orders. HEAD's sibling
  CEmptyData::Alloc 0x00CD4AC0 gives the same LNK2005 against its ctor 0x00CD4660. Option S: Alloc and ctor are both in FableWin register_scripts.obj
  (evidence/OPTION_S_fablewin.tsv).
- pk_all with --addrs (evidence/pk_addrs.tsv, logs/pk_addrs.txt): the implicit ctor copy is EQ to 0x00CD4620 (18 bytes) and the ??_G copy is EQ to 0x00CD4A90.
  The other 3 NOADDR copies are CScriptDataBase's inline members.
- R1: R1_CTOR_FLAGS.tsv (landing beh2) marks the default ctor compiler-generated in both Ego_r and FableWin.
