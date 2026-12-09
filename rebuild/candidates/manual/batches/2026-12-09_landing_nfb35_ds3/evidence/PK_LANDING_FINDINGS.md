# ds3: landing-form pk (tools/pkland.py = land_check stage_pk, the coordinator's command line) -- 3 findings, all by-name artefacts

PKLAND.txt (HEAD objects built on the tree as csd + ds1 + ds2 leave it; new objects from the after sandbox):
    00c57310: gained copy, not EQ, reachable (R524-1): NOADDR static 10 y y  __ehhandler$??1CSalOutputDs@@UAE@XZ
    012162b0: gained copy, not EQ, reachable (R524-1): NOADDR static 10 y y  __ehhandler$??1CSalOutputDs@@UAE@XZ
    012162b0: gained copy, not EQ, at a table address (NF532-4): NOREAD NOREAD 9cc56e60 a pickany 7  ??1CSalOutput@@UAE@XZ
Same two kinds as run csd (runs/csd/evidence/PK_LANDING_FINDINGS.md; landed precedent batches/2026-12-02_landing_wfm4_eax); no row change removes them.

1. `__ehhandler$??1CSalOutputDs@@UAE@XZ`: the destructor's own EH handler under the new parent name. HEAD's objects have the same static with
   the same verdict under the old name (`__ehhandler$??1CDisplayManager@@QAE@XZ`, PKLAND_head_00c57310.tsv / _012162b0.tsv). It is byte-identical
   to retail 0x012162B8: retail 0x00C57310 starts `6A FF 68 B8 62 21 01` (push offset 0x012162B8); retail 0x012162B8 =
   `B8 B0 08 37 01 E9 72 88 9E FF` = mov eax, 0x013708B0 (FuncInfo magic 19930520) ; jmp 0x00BFEB34 (__CxxFrameHandler).
   pk_all: `EQ EQ 012162b8` with `--funclet` (sources a2,o: derived from the parent's own relocation) and with `--addrs` (source o) on both
   objects (PKLAND_funclet_012162b0.tsv, PKLAND_addrs_00c57310.tsv, PKLAND_addrs_012162b0.tsv; addresses given in PKLAND_addrs.tsv).
2. `??1CSalOutput@@UAE@XZ` in the funclet object: the inline base destructor (engine/CSalOutputKS.h, FABLE_RETAIL_CSALOUTPUTKS_INLINE_MEMBERS),
   7 bytes. The verdict NOREAD is the funclet-row artefact (source a on a funclet address: 0x9CC56E60, only the low 16 bits are real); HEAD's
   funclet pk has the same line for the same copy under its stand-in name (`NOREAD NOREAD 9cc56e60 a pickany 7 ??1CDisplayManagerBase_00c57310@@QAE@XZ`).
   The copy is byte-identical to retail 0x00C56E60 (`C7 01 68 58 2B 01 C3`), which is where retail's funclet 0x012162B0 jumps
   (`8B 4D F0 E9 A8 0B A4 FF` -> 0x00C56E60): pk_all `EQ EQ 00c56e60 o` with `--addrs` in both objects and with `--funclet`.
   The name has no table line (FLAGS F-NFB35-5), so nothing else binds it; in the parent object the same copy is a note (NOADDR, reach n).

The objects for the --addrs / --funclet lines were compiled from the run's rows with tools/qc.sh / cc.sh (same flags, /EHsc; leaf SAME), after
the chain had deleted its object dirs. Notes listed by the gate (may land): NOADDR pick-any copies of B's header members
(??0CCodaObjectBase, ??0CSalOutput, ??1CSalOutput, ??_GCSalOutput) and per-TU `$L` funclet labels.

Two real findings of the first full pass were FIXED in the rows, not judged (PKLAND_first_pass.txt):
- `??_GCCodaObjectBase@@UAEPAXI@Z` NEQ at 0x00C3C840 (30 v 31 bytes) in the constructor TU 0x00C572F0 (and its thin includer 0x00C573C0):
  the two constructor rows now define B's inline-destructor opt-ins, as 0x00C57310 does; the copy is 31 bytes, EQ.
- `??_GCSalOutputDsReverb@@UAEPAXI@Z` NEQ at 0x00C56E40 (36 v 30 bytes) in the destructor TU 0x00C56D60: the row now carries /Ob1
  (CATALOG_CHANGES.tsv); the copy is retail's 30-byte call form, EQ. Reasoning in the row comment.
