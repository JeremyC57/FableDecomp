# STREAM/NEW -- 0x00C12E50 CSoundEventManager::PlayEvent + funclets 0x012117A5 / 0x012117AD (P50STREAM, 2026-12-03)
Base: HEAD 5ef8ed92ae (UNITS/pooled 0de86cdfe0 and UNITS/load landed); tables 02:51:54Z; no LANDING_IN_PROGRESS during the graded runs
(an earlier name_gate pass that overlapped the load landing was discarded and re-run).

| gate | result |
|---|---|
| vland non-strict | 00c12e50 RELOCATION_MATCH PASS; 012117a5 / 012117ad RELOCATION_MATCH PASS (funclet offsets 0x0 / 0x8), no WARN (evidence/grades) |
| vland strict | the same three RELOCATION_MATCH PASS, no WARN |
| tests (R-WFM4-1) | 00c12e50_test (row body + instrumented externals, real header classes) PASS; funclet tests PASS |
| pk_all --leaf | no copies, no NEQ (evidence/pk) |
| purity | genuine, no pragmas, no asm (row, funclet rows, tests) |
| name_gate (HEAD) | FAIL 3 = the RT-1 lines only (00c28380 / 00c283c0 / 00c283e0, `_012b4098`, confirmed by the coordinator); self DESC; 00c265b0 and 00c27c10 now DEBT (equal to their selfs after the units); 16 DEBT lines total, each pre-existing (DEBT.tsv) |
| definer link (EXPECT.txt first) | A 0 dups; B adds 0; planted control C adds exactly 1: ?PlayEvent@CSoundEventManager@@UAEHAAVCBank@LHA@@IIABVCEventPlayOptions@3@@Z |
| laymove | CStreamSoundBank under the PLAYEVENT opt-in (LHA::CBank base = the vptr word that was Unrecovered00[4]): m_pStream 4, m_samples 0x38, m_padding 0x4c, m_drivers 0x50, sizeof 0x64 -- the same asserts compile with and without the opt-in (evidence/laymove/sb_h.cpp, sb_n.cpp); CSoundEvent class->struct is a key change only (no layout) |
| headers | HEADERS/*.diff add-only, a/ b/ (CSoundEventList +6, CSoundEventSet +8, CSoundEventGroup +4, CSoundEventManager +16, CStreamSoundBank +16, new engine/LHA_CBank.h +18; CPKVoiceParams.h.diff is EMPTY: the Load declaration now comes from landed UNITS/load) |
| new header census | `class CBank` / `LHA::CBank` defined nowhere else in rebuild/include (LHA_CEngine.h holds only EOutputConfigs); record verified: Ego_r LF_CLASS 0x62D2D VCBank@LHA@@, vftable DeleteMe 0, GetAudioDriverCount 4, GetAudioDriver 8, RemoveDeferredTriggerTable 12, GetDeferredTriggerParams 16, SetBinaryLocation 20, ~CBank 24 |
| includer closure + objeq | FABLE_RETAIL_CSOUNDEVENTMANAGER_PLAYEVENT used by no landed row (census 0); the transitive closure of the changed headers (27 landed rows, incl. SoundPosition.h / CUnprovenSoundWorld_00c1c460.h / SoundPositionTransforms.h includers) OBJ EQUAL x27 with and without the overlay (evidence/includers_objeq.txt) |
| T3_PULL | only the nf419 whole-range pragma audit, not applicable (T3_PULL.tsv) |
| tracker (EXPECTED_MOVES first) | U -> UN: 00c12e50 none -> agree_descriptive; 012117a5 / 012117ad none -> agree_std; no other address changes; 0 new or wider splits -- as written |
| head/payload.json | no HEAD rows (new addresses): the file holds an empty authored list |
