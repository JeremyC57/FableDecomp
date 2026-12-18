# CXD_C8_BankFactory_1

Base: a6d4a82a37ead882c0609208f757a4dccf205ee0

## Pass 33 comparison

The earlier counts and evidence below describe the initial review. The current DECISIONS.tsv contains 6 proposed names. No earlier source patch is included.

The following previous self names are excluded. Their prior evidence is retained here only to explain the hold. Do not apply them from these notes.

- 00c08d40 (g14). The prior proof gained 1 reachable pick-any copy that differed. Resolve the emitting owners before a new port.

## Original review

Seven naming decisions across 18 assigned records. The tracker shows 11 standin and seven split_unknown. All 18 are free in the lane reservation scan, including the full direct caller chain. The pending check passed against 802 ledger lines after removing 00c16f00. The kit reservation check passed. No source, header claims, builds or measured moves.

## Factory and request

This explicitly supersedes the CXD_D8_SoundSystem_1 LEFT disposition for 00c08d40 and carries its seven related unwind rows. The prior g14 reachable pick-any mismatch remains a gate blocker. A new proof needs every emitter. The current decision links slot 10 at 012b1e24 to the concrete declaration in libpk/CSoundSystemOwner.h and traces its request through the entire loader. FableWin TPI 70b63 and 70b62 in engine/LHA_CSystem.h give the interface. CLoadBankOptions at 70c5d and 70abd accounts for both trigger scopes and the flag at +0bh skipped by the PC implementation. The factory copies bytes +8,+9,+a,+c,+d,+e into +c through +11 on the request and rounds the chunk at +8 using the bank alignment. libpk/CScriptHost.h and libpk/CBankProcessor.h establish that SBankRequest layout.

## Shared source and ABI

The 00c17640 source includes the three format readers, dispatcher and processor under FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23. The file manager, wide path, script host and request arrive there from 00c08d40. Match the logical source parameter order of 00c17640 for LoadBankByFormat and ProcessBankEntry. The independent 00c174a0 body still uses the opposite bank/path order and swaps the log and bank in its .lug call. Preserve private VC7.1 register assignment, including path in ESI and bank in EBX at 00c174a0. The .met branch calls ReadMetadataBank. The .lut branch calls ReadDeferredBank. The exact self spelling at 00c16f00 also occurs on 01211dc1 and 01211e45 in self_symbols.tsv, requiring coordinator disposition. The three unwind records for 00c174a0 likewise carry the .lut callee spelling.

At 00c16c10 the live 00c16f00 caller tests full EAX at 00c16fe7 after a call at 00c16fe2. The helper clears EAX at 00c16cc5 and sets AL at 00c16ccd. This supports the shared long declaration over the standalone bool inference. The source names for private operations are descriptive. No PDB or RTTI name found for those implementations. Insufficient naming evidence for proven private spellings.

Coordinate libpk/CScriptHost.h with EventScripts, the separate metadata path and file manager with BankMetadata, the record-list model with BankLists and the CBankData ownership helpers with AudioStorage. The metadata unwind rows at 01211e13, 01211e25 and 01211e30 remain attached to 00c17260 and 00c172f0 in BankMetadata. Recheck tracker, pending decisions and reservations after the shared models settle.

## Additional address references

- 00c16ce0  `?RunBankProcessor@@YGXPAVCScriptHost@@PAUCBankData@@PAVCLoadLog@@PBUSBankRequest@@@Z`  
  one-source:00c16d90. Builds a CBankProcessor with the data, bank and log and copies the trigger pointers and flags from the same request used by 00c17640.
- 00c16d90  `?ProcessBankEntry@@YGXPBUSBankRequest@@PAXPAVCLoadLog@@PAVCScriptHost@@@Z`  
  one-source:00c17640. The .lug branch reads local CBankData through ReadBankData and passes it to 00c16ce0. The wrapper source places the log before the bank.
- 00c17400  `?ReadMetadataBank@@YGXPAVCLoadLog@@PAXPAVCScriptHost@@PBUSBankRequest@@@Z`  
  one-source:00c17640. The .met branch obtains CBankData with ReadMetadataData and uses the same bank processor. The old track-node binder at 00c174a0 names the wrong operation.
