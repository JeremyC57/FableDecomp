# Overlay for 0x00C724F0 (B12B run 16) -- touches A-area headers (GameCODA SDK, NFB4 wave): add-only opt-ins only
Both copied from the CURRENT repo headers (2026-12-08); default branches token-identical; pin_asserts.py: nothing to pin.
- engine/CSalBuffer.h, FABLE_RETAIL_CSALBUFFER_OPENALVOICE_FRIEND: `friend class CSalOpenALVoice;` (// Inferred:) -- the native
  CSalOpenALVoice::GetBufferID reads the private CSalBuffer::m_OALBuffer at +0x30 directly (mov ecx,[eax+30h]); precedent
  CCodaEAX.h FABLE_RETAIL_CCODAEAX_VOICE_SET_PASS30 (inferred friend), CSalPlatform.h line 89.
- engine/CSalOpenALBuffer.h, FABLE_RETAIL_CSALOPENALBUFFER_GETID_INLINE: the declared `unsigned int GetID() const;` gets the inline
  body `{ return m_uiBuffer[0]; }` (// Inferred:) -- retail reads m_uiBuffer[0] with no call. The TU then also emits the COMDAT
  ?GetID@CSalOpenALBuffer@@QBEIXZ (unreferenced by the leaf; no retail address known, not in reloc_bindings).
