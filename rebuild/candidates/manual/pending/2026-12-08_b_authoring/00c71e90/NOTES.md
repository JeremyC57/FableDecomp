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
