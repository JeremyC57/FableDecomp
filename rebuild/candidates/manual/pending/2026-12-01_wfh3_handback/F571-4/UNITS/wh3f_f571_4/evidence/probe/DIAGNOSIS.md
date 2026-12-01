# Why NF571's probes read DIFFER(189v190) (WH3F, F571-4)

Reproduction, not a probe: NF571's draft (nf571_draft_repro.cpp = pending/2026-12-01_nf571_handback/drafts/0041735a_ov.cpp) compiled once
with ccl.py /O1 /Oy- and NF571's overlay, disassembled with llvm-objdump and compared with the retail listing of 0x0041735A (kept in work/).

- +0x00..+0x84 agree instruction for instruction, including the CWorldInit stores: three zero stores (ScavengeWorld +4, DefinitionManager
  +0xC, DisplayEngine +0x10, in that order), then Component and PlayerManager. The two fields the row overwrites before any call lose their
  zero stores, so the 5-field and the 3-field ctor bodies give the same bytes (NF571's two probes read the same DIFFER for this reason).
- The difference is the progress text. The draft passes an argument temporary `CCharString("Init World Init")`: VC7.1 pushes the bool and
  the float first, builds the temporary last and passes it with `mov ecx,eax` (one byte shorter). Retail builds the string first at
  [ebp-4] (push -1; push text; lea ecx,[ebp-4]; call ctor), then the float and bool, and passes `lea ecx,[ebp-4]`; it is destroyed
  before the slot-9 call. That is a block-scoped named local, the form HEAD's row already used.
- Probe 1 (the only probe): the 5-field inline ctor + the block-scoped `CCharString text(...)` local + a rewritten test: vland
  RELOCATION_MATCH PASS, non-strict and strict, leaf raw-equal 190 / 190. Probe 2 was not needed.
