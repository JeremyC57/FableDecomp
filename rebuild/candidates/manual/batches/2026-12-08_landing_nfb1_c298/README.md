# Landing NFB1 (2026-12-08): the naming fixes that hold account B's matched rows

Owner (2026-12-08, via B): "any naming changes that block your work are a priority to work on immediately with a new agent in their own
workspace". Agent NFB1 (`pending/2026-12-06_alloc_factories/BRIEF_NFB1.md`) handed back four runs. All four landed: one `tools:` commit and
three records with 13 rows. There are 5 tracker moves; agree_std 5,553 after.

| record | rows | frees B's |
|---|---|---|
| `marker/` (the `tools:` commit) | Catalog `Compiler = 'rtm-vs2003'`: RTM cl 13.10.3077 on the genuine VS .NET 2003 Vc7/include + lib, honoured wherever `qfe4035` is. A missing view prints NO_TOOLSET. Lane view: `FABLE_VC71_VS2003=$S/wine/vc71rtm_vs2003` (GOTCHAS). | (prerequisite) |
| this (c298) | `acctB_c298`: 0x00C28DC0 `_Xlen` and 0x00C29840 `_Ufill` respelt to the protected (IBE / IAE) spellings, 0x00C28FA0 → `std::fill`, 0x00C29340 → `std::_Uninit_copy`, all on `libpk/PKCHandleBasedMemoryPool.h`'s Dinkumware opt-in. The funclets 0x01213450 / 0x01213459 follow their parent (`funclets/`). Catalog: `/EHsc /Gr` (+ `/MD` for `_Xlen` and its funclets), `Compiler = 'rtm-vs2003'` on all but 0x00C28FA0 (`coordinator/catalog_c298.py`). | 0x00C298D0 + 0x00C29A30 / 0x00C29A3C |
| `..._salsw_filter` | 5 GameCODA SDK respellings (one source, `descriptive_names` basis `one-source:gamecoda-sdk`): 0x00C6BAE0 `CSalSwFilter::ProcessLP`, 0x00C6B9D0 `ProcessEQ`, 0x00C6B8C0 `ProcessLPFade`, 0x00C6B7C0 `ProcessEQFade`, 0x00C5AFC0 `CSalSwBaseVoice::StereoFilter`. | 3 of 0x00C5B7C0's 7 RELOC_NAME warnings (not yet freed) |
| `..._setfind_b2eb20` | 0x00B2EB20 → `??$find@K@?$_Rb_tree@JJ...@ABK@Z` (find<unsigned long> on set<long>), and its caller 0x00B2D9F0 through STLport 4.6.1's template `set::find<_KT>`. New add-only opt-in `FABLE_RETAIL_STLP_SET_FIND_TEMPLATE` in stlport/fable_map.h (H-NFB1-2). | 0x0082AFA0 (its RELOC_CONFLICT is gone; Q59-2 moot) |

The agent's per-run records are `AGENT_README.md` in each folder; its root hand-back files are here as `AGENT_*`.

## Rulings (coordinator)
1. **Marker: accept.** Before applying the patch, a QFE row (0x00C7B8F0), a default row (0x00C28FA0) and B's 0x0078FD60 regraded PASS with
   the patched tools. The ps1 branch is untested (no pwsh on the lane). This checkout's ps1 is CRLF, so the agent's CRLF variant of the ps1
   hunks was applied. Intended behaviour change: recheck now carries `Compiler`, so qfe4035 rows regrade on QFE.
2. **c298 funclets.** The lander held 0x01213450 / 0x01213459: they `#include` 0x00C28DC0's source, so their objects grade as `_Xlen`, and
   their self lines still carried the old public `QBE` spelling. They were re-landed alone (`funclets/`) with the parent's new `IBE` spelling
   as self; their regrade is RELOCATION_MATCH PASS.
3. **c298 pk:** `__ehhandler$?_Xlen@...IBEXXZ` is "gained" only because `_Xlen` was renamed. It is a static 10-byte EH stub with no retail
   address, and its disassembly equals HEAD's `...QBEXXZ` stub. The witness stage passed when run alone.
4. **Tracker:** exactly the expected moves. 0x0139C9F0 (`g_SalCaps`+0x68, a made-up `g_mixBlockLength` binding deleted by salsw_filter)
   leaves the tracker; the agent wrote that `-`, the tracker writes `None`.
5. **R-NFB1-2: accept.** 0x00B2D9F0 grades HEADER_POLICY under strict headers at HEAD and after alike: no new debt. The find<unsigned long>
   name rests on three sources: FableWin's `unsigned long graphic_index` key local, STLport 4.6.1 `_set.h` 171-173 forwarding `_KT`, and
   DEF59's exclusion (two physical copies need two link names, and 0x00616580 is find<long>). The byte match itself is consistent with the
   name, not discriminating (F-NFB1-8). The STL spelling tracks agree_std; no descriptive line, as Q57-2.
   stlport/fable_map.h's opt-in: ppid over 6,581 includers, 0 differ ignoring blank lines (15 differ only in blank lines).
6. **R-NFB1-1: respell first.** The three voice rows 0x00C5AF50 / 0x00C5B300 / 0x00C5B480 call SDK callees whose landed selves are the
   CAudioRingBuffer / CircularQueue / CSoftwareVoice stand-ins (about 20 landed users). One address keeps one name, so the stand-in respell
   wave (CAudioRingBuffer → CSalSwBuffer, CircularQueue → CCodaBufferQueue, the m_ProcessBuffer / m_FormatBuffer globals) lands first, then
   the voice rows. This is B-blocking (0x00C5B7C0), so it goes to a new agent now (`PRIORITY nfb2`), with H-NFB1-1 (StereoFilter's inline
   body → a declaration, an opt-in) and D-NFB1-1 (0x00C6B9A0 → `??0CSalSwFilter`).
7. **Derived lines:** salsw_filter's 4 and setfind's 1 hand lines re-bind the deleted pairs under the targets' own new selves (applied);
   setfind's 3 slot lines are slotscreen CONFLICTs (held).

## Table changes (for account B)
- c298: none.
- salsw_filter deleted `?FilterRampedWithGain@CStateVariableFilter@@QAEXPAFK@Z 00c6b7c0`, `?FilterRamped@CStateVariableFilter@@QAEXPAFK@Z 00c6b8c0`,
  `?Process@CVoiceFilter@@QAEXPAFK@Z 00c6b9d0`, `?ProcessRamped@CVoiceFilter@@QAEXPAFK@Z 00c6bae0`, `?g_mixBlockLength@@3KA 0139c9f0`, and added
  the four SDK spellings at the same targets (`DERIVED_TABLE_CHANGES_applied.tsv`).
- setfind deleted `??$find@J@?$_Rb_tree@JJ...ABJ@Z 00b2eb20` (witness 0x00B2D9F0) and added `??$find@K@...ABK@Z 00b2eb20`. Your
  `find<long>` → 0x00616580 line is no longer a second target. Multi-target 21 → 21 throughout.

## For B
- **0x00C298D0** (+ catch blocks): grade with `Compiler = 'rtm-vs2003'` and `/EHsc /Gr /MD` (F-NFB1-1), on the view above.
- **0x0082AFA0**: in the agent's sandbox regrade with the after-state tables, its RELOC_CONFLICT is gone.
- **0x00C5B7C0**: still held, on the three voice rows (ruling 6).

## Open (queued)
- `PRIORITY nfb2` (B-blocking, new agent): ruling 6.
- `PRIORITY def60`: the two c298 twins in AGENT_NAME_FIXES.tsv (0x00C28E50 `_Xlen<CHeader*>`, 0x00C28FC0 `fill<CHeader**>`).
