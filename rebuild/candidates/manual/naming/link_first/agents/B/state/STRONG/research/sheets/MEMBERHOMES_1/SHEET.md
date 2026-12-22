# MEMBERHOMES_1: four compiler-generated destructors and one Copy, on their header classes (SR26; nothing compiled)

## Names (all bound by landed callers already)
- 00455e59 ??1CSimVoice@@UAE@XZ. Sources: FableWin.pdb; caller 00455e90 is slot 0 of vtable 012337ac (RTTI CSimVoice).
- 00419352 ??1CNetworkClient@@UAE@XZ. Sources: FableWin.pdb; caller 00419365 is slot 0 of vtable 0122edac (RTTI CNetworkClient).
- 00419764 ??1CFrameRateSmoother@@UAE@XZ. Sources: FableWin.pdb; caller 0041977d is slot 0 of vtable 0122f168 (RTTI CFrameRateSmoother).
- 0047955b ??1COpinionDeedReactionDef@@UAE@XZ. Sources: FableWin.pdb; landed 00479466 and 00479630 destroy their elements with it.
- 00f25f00 ?Copy@CArenaCreatureDef@@UAEXPBVCDefClassBase@@@Z. Sources: Ego_r.pdb and FableWin.pdb; slot 19 of vtable 012fb358; its callee 00f25f10 is the landed operator= of the class.

## Rows to edit (5, drafts in src/)
- The four destructors: implicit destructor of the header class with the emission harness of landed 004e13df / 005f8736; size pragma after the includes.
- 00f25f00: the member on engine/CArenaCreatureDef.h, form of landed 00f25f50 (CArenaWaveDef::Copy).

## Header edits (text in hdr/EDITS.txt, all add-only opt-ins)
- NEW engine/CNetworkServer.h (hdr/CNetworkServer.h); engine/CNetworkClient.h (SERVER_MEMBER); engine/CFrameRateSmoother.h (IMPLICIT_DTOR); engine/COpinionDeedReactionDef.h (IMPLICIT_DTOR); engine/CArenaCreatureDef.h (ASSIGN_DECL). engine/CSimVoice.h: no edit.
- No other sheet of SR26 edits these headers.

## Owner's four conditions for the generated destructors (cite them in each README)
- (1) tpi_flags.py on Ego_r.pdb and on FableWin.pdb: `~<Class> void () [COMPGEN]` for all four classes and for CNetworkServer (run by SR26). (2) No retail body stores a vftable (read). (3) The match is the builder's part. (4) Names as above.

## Callers: no edit
- 00455e90, 0045c523, 00419365, 0041977d bind private stand-ins: "alias, leave". Their binding lines stay.
- Names of these deleting destructors for a later kit: ??_GCSimVoice, ??_GCNetworkClient, ??_GCFrameRateSmoother, ??_GCSimVoicesDef, all @@UAEPAXI@Z (FableWin.pdb or Ego_d).

## Settled: do not decide again
- The other rows that share the old names (?Destroy@Pair, OnDie) are other functions; they keep their text.
- The landed rows 00419323, 00415e50 and 00415e67 keep their local models.
- Fits in one kit with SPOTADDITION_DTOR (2 rows, the same form): 7 rows.

## Read or inferred
- Read: all rows, retail bytes, headers, both PDB type records.
- Inferred: that VC7.1 emits the small implicit destructors from the harness (landed at 26 bytes: 005f8736). For 0047955b also that the destructor of a vector of an enum leaves no loop; if it does, look at how the landed 00456010 (vector<ECreatureGeneratorGenerateType>) is written.

STATUS: READY TO TRY (compile the five)
CHECKED AT 5af3fec296
