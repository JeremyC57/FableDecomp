# Kit GEN_CODA_1: CODA and g_SalCaps are used as whole objects, and 29 functions of the sound library get their GameCODA names

**Fix.**
- **CODA, 0x0143BB58.** Six names stood for places inside the one object `?CODA@@3VCCodaContext@@A`: the voice, notification and EAX managers at +4 and +0x18, the error callback at +0x7C, the update flags at +0xA4. Nothing defines such a name, so each was an open name of the link. Every row that used one reads the member of CODA through engine/CCodaContext.h now. Seven more made-up names stood for the object itself; they are gone from the rows of this kit.
- **g_SalCaps, 0x0139C988.** The same for the capabilities structure: 13 names of places inside it, and three of the whole.
- **Names.** 29 functions of the CODA_ API, CCodaContext, CCodaListener, CSalPlatform and CSalContext carry the names of the GameCODA SDK 2.10, and their callers use them.
- **Definers.** 0x01224BA0 defines CODA with 0xA8 bytes. In the exe CODA starts at 0x0143BB58 and the next object at 0x0143BC00, which is the same size; the range lies behind the file data of .data, so both start as zero.

**Why one kit.** Rows of every part use the same names inside CODA and g_SalCaps, and a name can only leave the tables when its last user does. A part alone would leave the others with names that nothing defines.

**Names.** GameCODA has no PDB here. The SDK's CODAApi.lib is one source, so each name has a line in DESCRIPTIVE.tsv with the basis `one-source:gamecoda-sdk` and the evidence. `CreateCodaContext` (0x00C1C1A0) belongs to libpk and is a descriptive name (basis style). `?g_audioDirtyFlags@@3KA` leaves descriptive_names.tsv.

**Changed addends.** 24 rows refer to CODA or g_SalCaps with an offset where they named the place itself before. They are staged by `agent_tools/CX1/handown.py`; DATA_ADDEND.tsv has the pairs. Evidence for each pair is the SDK's symbol and the landed binding of the containing object (EXTRA_RULES, DATA_ADDEND evidence amendment). 0x01215020 is the unwind row of one of them, 0x00C3DCD0, and needs `leafeq --eh --data-addend`.

**Compiler flags.** 0x00C3FD20 (CSalPlatform::Create) is built with /EHsc now (CATALOG_EDITS.tsv), as the landed rows of the same SDK object are (0x00C3E3E0, 0x00C3E4F0). Its own code is the same with and without the flag. With it, every copy of a function with a home that the unit emits equals the exe; without it the deleting destructors of CSalOutputConfig and CSalOutputConfigDs do not.

**CCodaListener.** Its constructor 0x00C3CE50 is written in the class, as in the SDK, so CreateListener 0x00C3DCD0 has it in line and the two units do not define it against each other. Both units make an array of listeners in a helper that is never called, as the landed row 0x00C3D9A0 does; with it the class table holds the vector deleting destructor 0x00C3D9A0, as in retail. 0x00C3CE50 is built with /EHsc for the same reason (CATALOG_EDITS.tsv); its own code is the same without. The function changes its selection from NODUPLICATES to ANY by this: a rule 3 home in the confirmed form with the body in a guarded header opt-in and a helper in the row. The copies in 0x00C3DCD0 and 0x01215020 are compared with it in logs/listener_copies.txt.

**Class tables without RTTI.** 0x00C3FD20 emits the tables of CSalOutputConfigDs (0x012B5BB0) and of its base CSalOutputConfig (0x012B5BA0), which the constructor 0x00C3E3B0 stores. All eight slots were read in the exe and agree (VT_ACCEPT.tsv, logs/vt_00c3fd20.expected). `??_7CSalOutputConfig@@6B@` gets a binding and a descriptive line.

**Unwind rows.** 16 rows include the source of 0x00C1C110, 0x00C271F0, 0x00C27A60, 0x00C49650 or 0x00C49820 and nothing else. Their objects carry the new callee names of the parent. Only the `// Leaf:` line of 0x012133C0 changes: it names the parent's function now, as in the other unwind rows. 0x01215020 and 0x012160A0 follow parents that are renamed.

**Header edits.** All are switches that are off by default: CSalPlatform.h, CSalMixer.h, CodaPlatformDesc.h, CCodaContext.h, CodaProcessingTypes.h, CodaPositionApi.h, CCodaListener.h and CSalBuffer.h.

**Tests.** All 85 pass. Four tests bound old names and were rewritten (0x00C1C700, 0x00C33770, 0x00C49650, 0x00C49820), as was the one of 0x00C1C1A0.

**Left.**
- 0x0143BC2C, `?g_pSal@@3PAVCSalPlatform@@A`, keeps other names in rows outside this kit (g_pAudioMaster, g_pCodaSystem, g_pSoundCaps and others). They are no part of CODA.
- Three names stay in the tables because rows outside this kit still use them: `?GetDefaultSettings@@YGXPAUCDefaultSettings@@@Z` at 0x00C33400 (0x00C1C030, 0x00C1C0B0), `?g_AudioContext@@3UCAudioContext@@A` at 0x0143BDB0 (0x00C57460) and `?g_lastError_0143bb48@@3JA` (0x00C3D090).
- The class table of CAudioResources (0x012B3290, in 0x00C1C230 and 0x00C1C700) names its slot `Tick`, while 0x00C1C110 stands under a made-up name. That is as at HEAD. The cure needs the row 0x00C092D0 too and comes as a kit of its own.
- 0x00C599C0 keeps the literal 57.295776f. The exe has it; a draft of this row had 57.29578f.

**Debt.** 0x00C271F0 (CAudioFormat, CStreamBuffer, CSoundEventManager), 0x00C42DD0 (CEAXBuffer) and 0x00C52980 (CEAXListener) keep the local models they have at HEAD beside a shared header of the same class. The kit adds none; the three stand in HDR_AS_HEAD.txt with the other rows of that kind.

## Landing
- Queue subject: `land: 85 rows, the sound library uses CODA and g_SalCaps as whole objects`
- Body: `Rows of the sound library named places inside two global objects as if each were an object of its own, and nothing defines such names. They read the members of CODA and g_SalCaps now, and 29 functions carry their GameCODA names.`
