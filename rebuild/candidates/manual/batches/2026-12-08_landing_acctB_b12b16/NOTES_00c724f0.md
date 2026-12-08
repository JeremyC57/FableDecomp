# 00c724f0 -- MATCHED under the SDK name (run 16, B12B): ?GetBufferID@CSalOpenALVoice@@MAEHAAVCSalBuffer@@AAI@Z, MATCH, 1 grade
- Source 00c724f0.cpp: `ruiID = rBuffer.m_OALBuffer.GetID(); return 0;` on the shared SDK headers (CSalOpenALVoice.h QUEUE_CORE_PASS31
  declares slot 19 `virtual int GetBufferID(CSalBuffer&, unsigned int&);`, protected -> MAE). Opt-ins: CSalBuffer.h friend +
  CSalOpenALBuffer.h inline GetID (hdr/README.md, both `// Inferred:`, A-area SDK headers, add-only).
- fg MATCH; vt PASS (and FAIL with the store removed); vland strict MATCH PASS, no WARN/RELOC_; pick-any: pickany_vs_retail lists
  nothing; the TU's only other COMDAT is ?GetID@CSalOpenALBuffer@@QBEIXZ (leaf does not reference it; no retail address known).
- payload.json/oracle.tsv = this SDK-named row. payload.HOLD_name.json (GetSampleData) stays held, superseded; not for landing.
- Name basis: one source (GameCODA SDK header as reconstructed by Codex pass 31) + vtable 0x012BEE40 = CSalOpenALVoice (common base of
  0x012B8CC8 / 0x012B8D48, see run-15 notes) -> descriptive_names line needed (basis: SDK header, slot 19).
- COORDINATOR: slot 19 now has two spellings: this row GetBufferID; the landed override 0x00C73340 is
  ?GetSampleData@CAudioDeviceOpenAL@@UAEJPAUCAudioSample@@PAPAX@Z and its inline callee 0x00C732F0 ?GetPlaybackData@CSampleData@@QAEJPAPAX@Z
  (the SDK's CSalOpenALBuffer::GetStereoID(unsigned int&) shape: m_uiBuffer[0] when 2 channels, else MakeStereoBuffer + m_uiBuffer[1]).
  One slot = one name says 0x00C73340 should be ?GetBufferID@<derived voice>@@MAEHAAVCSalBuffer@@AAI@Z; the derived class (2D vs 3D for
  0x012B8D48) is not proven here, so no NAME_FIXES line. The landed callers 0x00C72C40 / 0x00C72A40 call slot 19 as PrepareBuffer(CItem*,
  unsigned long*) through the vtable (no relocation; bytes unaffected).

# 00c724f0 CAudioSource::GetSampleData -- MATCH (run 15, B12B), 1 grade
What made it match: nothing special -- plain C++ getter (`*data = sample->m_data.m_pSource; return 0;`), stock flags. A thiscall
virtual that never reads `this` gives retail's [esp+4] / [esp+8] loads and `ret 8`.
- vt PASS; vland strict: MATCH PASS, no WARN / RELOC_ lines; pickany_vs_retail: no copies (TU emits only the leaf).
- Naming (descriptive, libpk): slot 19 of CAudioSource vtable 0x012BEE40 (+ inherited by 0x012B8CC8). The override 0x00C73340 is landed
  and registered in descriptive_names.tsv as ?GetSampleData@CAudioDeviceOpenAL@@UAEJPAUCAudioSample@@PAPAX@Z; one slot = one name, so
  this row uses GetSampleData(CAudioSample*, void**) with that row's CSampleData/CAudioSample model.
- COORDINATOR: conflicting landed spellings of the same slot. The landed callers CAudioSource::QueueNextBuffer 0x00C72C40 and
  CAudioSource::SetSourceProperty 0x00C72A40 declare slot 19 as `virtual long PrepareBuffer(CItem* item, unsigned long* bufferId)`
  (and use the value as an OpenAL buffer id); `CItem` there collides with engine/CItem.h (NInventory, 0x14 bytes) and libpk/CItem.h
  (keyed trigger items), so a local CItem definition cannot pass strict headers. Class labels also disagree (CAudioSource for
  0x012BEE40, CAudioDeviceOpenAL for 0x012B8D48 whose ctor chains to CAudioSource's 0x00C72600, C3DAnimationUtil / CVtable_012bee40
  for 0x00C72600 itself). No two-source proof either way -> not a NAME_FIXES line; needs a descriptive_names line for 0x00C724F0
  (basis: override 0x00C73340 spelling, vtable slot 19).

## Name on hold (supersedes the naming above; payload.json = bytes proof only, NOT for landing as GetSampleData)
- SDK evidence found after packaging: engine/CSalOpenALVoice.h (opt-in FABLE_RETAIL_CSALOPENALVOICE_QUEUE_CORE_PASS31, Codex pass 31,
  GameCODA 2.10 SDK) declares the voice's first own virtual `virtual int GetBufferID(CSalBuffer&, unsigned int&);` (protected) = slot 19
  after CSalBaseVoice's 19. It fits both landed callers (QueueNextBuffer 0x00C72C40 / SetSourceProperty 0x00C72A40 pass a queued buffer and
  use the id as an AL buffer name) and this body: CSalBuffer (engine/CSalBuffer.h) holds `CSalOpenALBuffer m_OALBuffer` at +0x30 whose
  first member is `unsigned int m_uiBuffer[2]` (CSalOpenALBuffer.h declares `unsigned int GetID() const;` and `int GetStereoID(unsigned
  int&);`). So retail is most likely `uiID = rBuffer.<m_OALBuffer>.GetID(); return C_OK;` and 0x00C73340 is the 2D voice's override
  through GetStereoID (out of line at 0x00C732F0).
- Class: vtable 0x012BEE40 is the base of 0x012B8CC8 (ctor 0x00C564C0 calls 0x00C72600, which stores 0x012BEE40), so 0x012BEE40 =
  CSalOpenALVoice (NF441 held this as a tie with CSalOpenAL3DVoice). Proposed leaf ?GetBufferID@CSalOpenALVoice@@MAEHAAVCSalBuffer@@AAI@Z
  (one-source: gamecoda-sdk header; SDK tree not on this lane, so not re-verified with llvm-nm).
- Why not re-authored this run: m_OALBuffer is private in CSalBuffer and GetID has no inline body in the header -> needs an inferred
  friend/accessor opt-in (precedent: CCodaEAX.h FABLE_RETAIL_CCODAEAX_VOICE_SET_PASS30 `// Inferred:` friend) plus an inline GetID;
  and A's SalSw/OpenAL voice naming wave (NFB4, rulings R-NFB4-1..4 pending) covers CSalOpenALVoice.h. Coordinator decides.
- Checked by disassembly (run 15): ctor 0x00C72600 calls the voice-base ctor 0x00C59BA0 and stores 0x012BEE40; ctors 0x00C564C0 and
  0x00C56810 both call 0x00C72600, then store 0x012B8CC8 / 0x012B8D48. So 0x012BEE40 is the common base of both derived voices.
- NOT verified: neither CSalOpenAL2DVoice.h nor CSalOpenAL3DVoice.h declares GetBufferID, so "0x00C73340 is the 2D voice's override"
  is inferred from its mono->stereo body only; the CSalBuffer +0x30 offset of m_OALBuffer is not compile-checked here.
- payload.json / oracle.tsv renamed to payload.HOLD_name.json / oracle.HOLD_name.tsv so they are not swept as a landing.
