# Kit GEN_CODA_1: CODA and g_SalCaps are used as whole objects, and 29 functions of the sound library get their GameCODA names

**Fix.**
- **CODA, 0x0143BB58.** Six names stood for places inside the one object `?CODA@@3VCCodaContext@@A`: the voice, notification and EAX managers at +4 and +0x18, the error callback at +0x7C, the update flags at +0xA4. Nothing defines such a name, so each was an open name of the link. Every row that used one reads the member of CODA through engine/CCodaContext.h now. Seven more made-up names stood for the object itself; they are gone from the rows of this kit.
- **g_SalCaps, 0x0139C988.** The same for the capabilities structure: 13 names of places inside it, and three of the whole.
- **Names.** 29 functions of the CODA_ API, CCodaContext, CCodaListener, CSalPlatform and CSalContext carry the names of the GameCODA SDK 2.10, and their callers use them.
- **Definers.** 0x01224BA0 defines CODA with 0xA8 bytes. In the exe CODA starts at 0x0143BB58 and the next object at 0x0143BC00, which is the same size; the range lies behind the file data of .data, so both start as zero.

**Why one kit.** Rows of every part use the same names inside CODA and g_SalCaps, and a name can only leave the tables when its last user does. A part alone would leave the others with names that nothing defines.

**Names.** GameCODA has no PDB here. The SDK's CODAApi.lib is one source, so each name has a line in DESCRIPTIVE.tsv with the basis `one-source:gamecoda-sdk` and the evidence. `CreateCodaContext` (0x00C1C1A0) belongs to libpk and is a descriptive name (basis style). `?g_audioDirtyFlags@@3KA` leaves descriptive_names.tsv.

**Changed addends.** 24 rows refer to CODA or g_SalCaps with an offset where they named the place itself before. They are staged by `agent_tools/CX1/handown.py`; DATA_ADDEND.tsv has the pairs. Evidence for each pair is the SDK's symbol and the landed binding of the containing object (EXTRA_RULES, DATA_ADDEND evidence amendment). 0x01215020 is the unwind row of one of them, 0x00C3DCD0, and needs `leafeq --eh --data-addend`.

**Header edits.** All are switches that are off by default: CSalPlatform.h, CSalMixer.h, CodaPlatformDesc.h, CCodaContext.h, CodaProcessingTypes.h, CodaPositionApi.h, CCodaListener.h and CSalBuffer.h.

**Tests.** Four tests bound old names and were rewritten (0x00C1C700, 0x00C33770, 0x00C49650, 0x00C49820), as was the one of 0x00C1C1A0.

**Left.**
- 0x0143BC2C, `?g_pSal@@3PAVCSalPlatform@@A`, keeps other names in rows outside this kit (g_pAudioMaster, g_pCodaSystem, g_pSoundCaps and others). They are no part of CODA.
- 0x00C599C0 keeps the literal 57.295776f. The exe has it; a draft of this row had 57.29578f.

**Debt.** None.
