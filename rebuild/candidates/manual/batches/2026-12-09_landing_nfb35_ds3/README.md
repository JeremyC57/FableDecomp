# Landing nfb35_ds3 (2026-12-09, account A, agent NFB35): DS output cut 3 of 3

Eleven rows on engine/CSalOutputDs.h (no header change; the file equals main's): the constructors, destructors and deleting destructors
of CSalOutputDs and CSalOutputDsReverb, the shared retail slot-4 body, and the binder port of their creator 0x00C3EC80. Bytes unchanged:
RELOCATION_MATCH x10, MATCH x1, non-strict and strict. This closes the 18-row DS output cut (ds1 + ds2 + ds3, after csd).
- Selves: 0x00C572F0 `??0CSalOutputDs` (SDK), 0x00C57310 `??1CSalOutputDs` (slot-position) and its funclet 0x012162B0, 0x00C573C0
  `??_GCSalOutputDs` (slot-position), 0x00C56D30 `??0CSalOutputDsReverb` (SDK; resolves T3 nf372), 0x00C56D60 `??1CSalOutputDsReverb`
  (SDK), 0x00C56E40 `??_GCSalOutputDsReverb` (slot-position), 0x00C572C0 `CSalOutput::CreateReverbBuffer` (style; resolves T3 nf404).
- 0x00C3EC80 (self unchanged): `new CSalOutputDs` / `new CSalOutputDsReverb` from the header replace two classes named by address. Its
  funclets 0x01215140 / 0x0121514B are in the run with unchanged sources so they are regraded on the changed parent.
- RN-NFB35-4 (coordinator): accepted. T3 nf404 asked who 0x00C572C0 is; the reference census finds the body only as slot 4 of six
  CSalOutput-family vftables (evidence/SLOT4_REFERENCES.txt), so a style name with a descriptive line resolves it.
- Catalog: 0x00C56D60 gets CompilerFlags `/O2 /Oy /W3 /Ob1`, applied before the lander. Without it the TU's pick-any
  `??_GCSalOutputDsReverb` is the 36-byte form with the destructor expanded (a gained NEQ at table address 0x00C56E40); with it, retail's
  30-byte call form (EQ). The leaf is the same 11 bytes either way. That the whole retail TU was /Ob1 is inferred (DEBT D-NFB35-5).
- Table: 7 deletes (stand-in spellings incl. `??_7CDisplayManager@@6B@` at 0x012B8DF8), 6 adds. descriptive_names: 9 lines added (7 rows,
  vftables 0x012B8DF8, 0x012B8D98). T3: nf372 and nf404 pulled.
- Tracker: nine addresses -> agree_descriptive, 012162b0 -> agree_std (from-states as the agent measured them).

## pk gate waiver (coordinator)
The landing run stops at pk on three by-name findings of the csd kind; they are waived with evidence (evidence/PK_LANDING_FINDINGS.md):
- `__ehhandler$??1CSalOutputDs@@UAE@XZ` in 0x00C57310 and 0x012162B0: the destructor's own EH handler, present at HEAD under the old name;
  equal to retail 0x012162B8 (coordinator read: mov eax, 0x013708B0 ; jmp 0x00BFEB34 __CxxFrameHandler).
- `??1CSalOutput@@UAE@XZ` in the funclet object, NOREAD at a bogus source-a address: EQ at retail 0x00C56E60 with --addrs / --funclet; the
  retail funclet 0x012162B0 jumps there (coordinator read: `8b 4d f0` mov ecx,[ebp-0x10] ; jmp 0x00C56E60). HEAD's funclet pk has the same
  line under the stand-in name.
Two real NEQ copies found by the agent were fixed in the rows (`??_GCCodaObjectBase` through B's existing inline-destructor opt-ins, and the
/Ob1 flag above), not waived. The witness stage, skipped by the pk stop, was run alone afterwards (WITNESS.log).

## RN-NFB35-6 (coordinator): /Ob1 on 0x00C56D60 accepted
The flag is added for a non-leaf reason (the TU's pick-any `??_GCSalOutputDsReverb` at table address 0x00C56E40), which is the reason it
needs a ruling. Accepted: one /Ob1 unit reproduces every function of CSalOutputDsReverb including retail's 30-byte `??_G`, /Ob2 cannot give
that form in either source order, and /Ob1 is already the landed reading for 16 other GameCODA rows of the same library (0x00C6CA20 ..
0x00C71400). Still inferred: that the retail unit was built /Ob1 (the vendor's 2.10 build is /Ob2). The unit's other three rows
(0x00C56D30, 0x00C56E40, 0x00C56D70) grade SAME with or without it (agent's OB1_UNIT_CHECK.txt); giving them the flag too is a later
three-line catalog follow-up (D-NFB35-5), not part of this landing.
