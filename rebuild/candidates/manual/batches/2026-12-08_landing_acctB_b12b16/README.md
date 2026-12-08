# B12B run-16 landing, 2026-12-08 (Account B): eight rows

All eight pass strict headers with no WARN and a passing test. The rows that include the changed audio SDK headers (directly or through
CSalSwBaseVoice.h) regrade PASS: 1 MATCH, 9 RELOCATION_MATCH. No landed row includes libpk/CEventScript.h.

**0x00C2CBD0 CEventScript::CEventScript(CScriptOwner*)**, RELOCATION_MATCH, /EHsc, 3 grades. The name is descriptive (descriptive_names line).
The manifest label CQ_GuildTrainingPreMeleeScript_Initialize is a propagated label.
- The model: the owner is CEventScript's first member (+4), set in its init list; CScriptRoot is a data-less interface. VC7.1 then loads the owner
  after the EH this-spill, as retail does and as the landed libpk siblings 0x00C1F640.. do.
- Second source: retail 0x00C2CD10 is the root's default ctor (vtable store only), byte-identical to our emitted copy. It is unlanded.
- Header (coordinator decision 2026-12-08): libpk/CEventScript.h FABLE_RETAIL_LIBPK_EVENT_SCRIPT_OWNER_MEMBER moves m_pOwner into CEventScript
  under the opt-in.
  - The default branch keeps the old layout and its sizeof(CScriptRoot)==8 assert. The opt-in branch asserts ==4 and offsetof(m_pOwner)==4.
  - The seven following asserts are pinned _AT. No landed file includes the header.
  - The landed dtor 0x00C2CC60 keeps its local model; its bytes do not depend on the layout.
- Pick-any: all copies with a known retail address are EQ (~CScriptRoot, ~PKCTRList<CEvent>, ~CEventContainer, ~CFlagOverride, five ??_G and
  ??0CScriptRoot). The leaf references none directly.
- NAME_FIXES_00c2cbd0.tsv (8 lines, queued as acctB_b12b16):
  - ~CEventScript 0x00C2CC60 is UAE (virtual), not QAE;
  - the placeholder ~T / ~CVtable_012b46b8 / CLandscapeBackgroundPatch spellings at 0x00C2C700 / 0x00C2D030 / 0x00C2D0A0 / 0x00C2D080 / 0x00C2C6E0;
  - 0x00C2CD90 and 0x00C147D0 rest on their callers (their bodies equal the base dtors).

**Unwind funclets 0x012139DB / E3 / EB / F6**, RELOCATION_MATCH. Each is a thin row that includes the parent's landed file (funclet offsets
0x0 / 0x8 / 0x10 / 0x1B). The FuncInfo state table matches retail: 4 states (-1, 0, 0, 2). Their jump targets are ~CScriptRoot,
~PKCTRList<CEvent>, ~CEventContainer and ~CFlagOverride.

**0x00C724F0 CSalOpenALVoice::GetBufferID**, MATCH. One-source SDK name (descriptive_names line); it supersedes the held GetSampleData packaging.
- Touches A-area GameCODA SDK headers, add-only, each marked `// Inferred:`:
  - engine/CSalBuffer.h FABLE_RETAIL_CSALBUFFER_OPENALVOICE_FRIEND (friend class CSalOpenALVoice; the CCodaEAX precedent);
  - engine/CSalOpenALBuffer.h FABLE_RETAIL_CSALOPENALBUFFER_GETID_INLINE (`GetID() { return m_uiBuffer[0]; }`).
  Both are needed: retail reads m_OALBuffer.m_uiBuffer[0] at +0x30 with no call. The coordinator accepts the inline body as a second Inferred
  construct.
- Slot 19 now has two spellings: the landed override 0x00C73340 is ?GetSampleData@CAudioDeviceOpenAL... The derived class is unproven, so no
  NAME_FIXES line was filed.

**0x00C0B7B0 CRampedParam::Update(float)**, RELOCATION_MATCH, 14 grades, on libpk/CFader.h's existing opt-ins.
- One shared `m_time = m_duration;` tail, and the value update as one statement.
- NAME_FIXES: the landed 0x00C38550 binds this address as @SubPeek@8; it is ?Update@CRampedParam@@QAEXM@Z.
- Recheck it after A's NFB5 ramped-parameter landing.

**0x00C755B0 CFloatLongReverb::Create**, RELOCATION_MATCH, 2 grades. It uses the SDK name, with existing opt-ins only.
- The fistp at 0x00C75612 comes from the shared libpk/FtoL.h ds_ftoi (a `// Retail-asm:` line; no asm in the row), as in the landed CFloatEcho::Create.
- It supersedes the old CReverbDiffuser drafts.

Parked: 0x00C780C0 CFloatReverbParameterTranslator::UpdateDiffusion, DIFFER(113v133), 11 grades (pending/2026-12-08_b_authoring/00c780c0).
