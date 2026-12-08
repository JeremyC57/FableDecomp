# 00c71e90 -- MATCHED (run 18, B12B): RELOCATION_MATCH
What made it match: the SDK form from the run-15 plan on first grade (GetOpenAL().EAX{Set,Get}(guid, property, m_uiVoice, value, size) + the 0x00C564F0 switch, default EnumToCRESULT). The blocker was headers, not codegen:
- CSalOpenAL.h (CodaEnvironment.h) and CSalVoice.h (CCodaObject.h) define CCodaObject twice unless a CCodaObject.h-model macro is set: FABLE_RETAIL_CCODACONTEXT_PROCESS (no byte effect: TU emits only the leaf + inline COMDATs, no vftable/ctor/dtor).
- With CSalOpenAL.h and CSalOpenALVoice.h both in the overlay, cl.exe HUNG (fg TIMEOUT x2, not grades) because CSalOpenAL.h's bare-name includes (CodaEnvironment.h, EAX40.h, CCodaObjectBase.h) no longer resolve; fixed by unchanged copies in hdr/ (README). fg's pkill pattern ('wine/q/<addr>') misses cl.exe's Z:\ backslash path: kill the PID by hand.
- -3 = C_ERR_INVALIDPARAM (retail CodaGetErrorString 0x00C3CBD0 string).
Checks: vt.py PASS (test able to fail: -4 mutant FAIL on 00c71e10); strict vland PASS; 1 WARN RELOC_NAME g_OpenAL -> 0x0143BDB0 labelled g_AudioContext: the landed SDK spelling g_OpenAL (0x00C71870 / 0x00C4DE00 bind it) vs the chunk590 descriptive label / 0x00C72AF0 binding; NAME_FIXES.tsv. Pick-any: emitted COMDATs EnumToCRESULT, CSalOpenAL::EAX{Set,Get}, GetOpenAL, none bound at HEAD (pickany_vs_retail: no lines), leaf references CSalOpenAL inline copies? no (expanded; leaf calls only ALGetProcAddress 0x00C4D740 and the pointer).
Name: descriptive one-source:gamecoda-sdk (descriptive_names line for the coordinator).

# 00c71e10 (and twin 00c71e90) -- not graded (run 15, B12B): planned form recorded, context budget ended the run
- Identity: slot 15 / 16 of vtable 0x012BEE40 (= CSalOpenALVoice, see 00c724f0 NOTES) and 0x012B8CC8; base CSalBaseVoice slots
  15/16 are EAXSet / EAXGet (engine/CSalBaseVoice.h; landed base 0x00C597E0 ?EAXSet@CSalBaseVoice@@UAEHPBU_GUID@@HPAXH@Z). Leaves:
  ?EAXSet@CSalOpenALVoice@@UAEHPBU_GUID@@HPAXH@Z (0x00C71E10, "EAXSet" 0x012B8B80, g_OpenAL+0xF0) and
  ?EAXGet@CSalOpenALVoice@@UAEHPBU_GUID@@HPAXH@Z (0x00C71E90, "EAXGet" 0x012B8B88, g_OpenAL+0xF4). Byte twins except those.
- Body: int error = GetOpenAL().EAXSet(guid, property, m_uiVoice /*+0x58*/, value, size); switch (error) { AL_NO_ERROR -> C_OK;
  AL_INVALID_NAME / AL_INVALID_VALUE (shared) and AL_INVALID_OPERATION (own body) -> -3; default -> GetOpenAL().EnumToCRESULT(error) }.
  Take the switch shape from landed 0x00C564F0 (CAudioContext::SetEAXGlobalProperty, same compare tree, its NOTES explain the layout).
- Headers: CSalOpenAL.h already has the inline EAXSet (ALGetProcAddress path = retail) and EnumToCRESULT; it lacks EAXGet / m_pEAXGet
  (add-only opt-in needed for 00c71e90). CSalOpenALVoice.h needs add-only override declarations for EAXSet/EAXGet (evidence: the vtable
  slots). The -3 result has no named constant in the shared headers (CodaPCM.h has C_OK/-5/-9/-14 only): SDK name needed.
- Check first: A's NFB4 SalSw wave (rulings R-NFB4-1..4) covers CSalBaseVoice.h / CSalOpenALVoice.h.
