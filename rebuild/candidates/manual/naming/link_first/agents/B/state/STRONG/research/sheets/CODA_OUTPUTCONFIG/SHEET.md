# CODA_OUTPUTCONFIG: GameCODA CODA_GetOutputConfig and the two CSalPlatform getters it calls

## Names
- 00c3ea60 ?GetOutputConfig@CSalPlatform@@QAE?AW4COUTPUTCONFIG@@XZ. GameCODA SDK 2.10 CODAApi.lib (scratch disassembly of the archive, read by the reader): SalPlatform.obj defines both getters and ApiGlobal.obj defines _CODA_GetOutputConfig@8 with exactly the retail bytes and call order; landed _CODA_SetOutputConfig@8 00c335c0 and engine/CCodaContext.h (CODA 0143bb58, m_pSal +4) fit. Only 00c3ea80 is in the 586 list: claim 00c3ea60 and 00c33590.
- 00c3ea80 ?GetSpeakerSeparation@CSalPlatform@@QBEHXZ. GameCODA SDK 2.10 CODAApi.lib (scratch disassembly of the archive, read by the reader): SalPlatform.obj defines both getters and ApiGlobal.obj defines _CODA_GetOutputConfig@8 with exactly the retail bytes and call order; landed _CODA_SetOutputConfig@8 00c335c0 and engine/CCodaContext.h (CODA 0143bb58, m_pSal +4) fit. Only 00c3ea80 is in the 586 list: claim 00c3ea60 and 00c33590.
- 00c33590 _CODA_GetOutputConfig@8. GameCODA SDK 2.10 CODAApi.lib (scratch disassembly of the archive, read by the reader): SalPlatform.obj defines both getters and ApiGlobal.obj defines _CODA_GetOutputConfig@8 with exactly the retail bytes and call order; landed _CODA_SetOutputConfig@8 00c335c0 and engine/CCodaContext.h (CODA 0143bb58, m_pSal +4) fit. Only 00c3ea80 is in the 586 list: claim 00c3ea60 and 00c33590.

## Rows to edit (6; symbols and opt-ins: rows.tsv)
- 00c3ea80 (draft, NOT compiled: /opt/fable_lane/sr/sheets/CODA_OUTPUTCONFIG/src/00c3ea80.cpp): port to engine/CSalPlatform.h (new declaration opt-in); new self.
- 00c3ea60 (draft, NOT compiled: /opt/fable_lane/sr/sheets/CODA_OUTPUTCONFIG/src/00c3ea60.cpp): the same; m_pOutputConfig +0x188; new self.
- 00c33590 (draft, NOT compiled: /opt/fable_lane/sr/sheets/CODA_OUTPUTCONFIG/src/00c33590.cpp): the SDK C function over CODA.GetSal(); declaration in engine/CodaPositionApi.h; new self.
- 00c1c700 (draft, NOT compiled: /opt/fable_lane/sr/sheets/CODA_OUTPUTCONFIG/src/00c1c700.cpp): calls CODA_GetOutputConfig from the header.
- 00c59960 (draft, NOT compiled: /opt/fable_lane/sr/sheets/CODA_OUTPUTCONFIG/src/00c59960.cpp): g_pCodaSystem->GetOutputMode() is g_pSal->GetOutputConfig(); mode 2 is C_OUTPUT_MONO.
- 00c599c0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/CODA_OUTPUTCONFIG/src/00c599c0.cpp): the same.

## Settled: do not decide again
- The return type of CODA_GetOutputConfig is not in the C symbol; the header writes void like the other C functions here.
- 00c599c0 includes CSalSw3DVoice.h, which may already pull CSalPlatform.h in: the define stands above it for that reason.

## Read or inferred
- Read: retail and SDK bytes of the three, headers, callers.
- Inferred: the opt-in combination compiles; the enum compare gives the same immediates.

STATUS: READY TO TRY (compile all six)
