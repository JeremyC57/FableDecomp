# CXD_D9_SalRenderHrtf_1

Base: 3394cca481627981f775fa8868b7883eea35ab0f

Decisions only. The 22 names cover both full HRTF renderers, their virtual tables and their FIR initialization helpers. No landing gate pass or tracker moves are claimed. Header claims: none.

## Evidence

GameCODA 2.10 CODAApi.lib supplies the MMX names. The SSE2 names follow the retail dispatch branches, the corresponding MMX functions, and the CSalRenderPanDelaySSE2 spelling. These are descriptive proposals except for the two compiler-generated deleting destructors. The two FIR helpers take different tap counts from the SDK.

Retail CSalSw3DVoice::CreateRenderer at 00c55270 selects the two constructors. The following function addresses were read directly from the five virtual slots starting at each table address.

| Table | Delete | ClearFilterHistory | Process | SetGain | SetPosition |
| --- | --- | --- | --- | --- | --- |
| 012bedcc | 00c70a30 | 00c701e0 | 00c70480 | 00c70840 | 00c708a0 |
| 012bede0 | 00c71400 | 00c70bc0 | 00c70e50 | 00c71210 | 00c71270 |

| Address | Proposed symbol | Support |
| --- | --- | --- |
| 012bedcc | `??_7CSalRenderHrtfMMX@@6B@` | Retail constructor 00c70120 and destructor 00c701d0 both install this five-slot table. SDK CSalRenderHrtfMMX order matches the CSalRender.h overrides. |
| 00c70120 | `??0CSalRenderHrtfMMX@@QAE@XZ` | CSalSw3DVoice::CreateRenderer 00c55270 selects C_HRTF_FULL in its MMX branch, allocates 0x66c bytes and calls this constructor. It installs 012bedcc. |
| 00c701d0 | `??1CSalRenderHrtfMMX@@UAE@XZ` | Restores 012bedcc and jumps to CSalRender::~CSalRender at 00c6e630. Slot zero at 00c70a30 calls this destructor. |
| 00c70a30 | `??_GCSalRenderHrtfMMX@@UAEPAXI@Z` | Table 012bedcc slot 0 calls 00c701d0 and conditionally frees the object via 00c3c370 when flags bit 0 is set. |
| 00c701e0 | `?ClearFilterHistory@CSalRenderHrtfMMX@@UAEXXZ` | Table 012bedcc slot 1 clears the previous 64 samples below the aligned audio pointer with MMX stores. |
| 00c70480 | `?Process@CSalRenderHrtfMMX@@UAEXPBFAAY03PAH@Z` | Table 012bedcc slot 2 mixes 128 samples to four outputs, crossfades the two filter sets on change and saves the previous 64 samples. Signature from SDK and CSalRender.h. |
| 00c70840 | `?SetGain@CSalRenderHrtfMMX@@UAEXMPBM_N@Z` | Table 012bedcc slot 3 compares gain and two channel levels before calling UpdateFilters at 00c70750. |
| 00c708a0 | `?SetPosition@CSalRenderHrtfMMX@@UAEXMMMMPBM_N1@Z` | Table 012bedcc slot 4 looks up a directional filter pair at 00c400d0, computes front and rear gains and calls UpdateFilters at 00c70750. |
| 00c70750 | `?UpdateFilters@CSalRenderHrtfMMX@@AAEX_N@Z` | Both gain and position setters call this private method to update two current or pending filters under the renderer lock via 00c705b0. |
| 00c705b0 | `?Params3DInit@CSalRenderHrtfMMX@@AAEXPAUFilterHrtfMMX@@MPBUFirFilter@@@Z` | Called twice by 00c70750, sets gain, delay and coefficient rows via 00c78970. SDK Params3DInit takes FilterHrtfMMX*, float and const FirFilter*. |
| 00c78970 | `_mmxFirInitScale` | 00c705b0 passes a 25-tap filter, phase, output and gain. Same reverse scale by 32768 as SDK mmxFirInitScale (57 taps in SDK), with four phases and 33-short stride. |
| 012bede0 | `??_7CSalRenderHrtfSSE2@@6B@` | Retail constructor 00c70b00 and destructor 00c70bb0 both install this five-slot table. SDK CSalRenderHrtfMMX order matches the CSalRender.h overrides. |
| 00c70b00 | `??0CSalRenderHrtfSSE2@@QAE@XZ` | CSalSw3DVoice::CreateRenderer 00c55270 selects C_HRTF_FULL in its SSE2 branch, allocates 0xc6c bytes and calls this constructor. It installs 012bede0. |
| 00c70bb0 | `??1CSalRenderHrtfSSE2@@UAE@XZ` | Restores 012bede0 and jumps to CSalRender::~CSalRender at 00c6e630. Slot zero at 00c71400 calls this destructor. |
| 00c71400 | `??_GCSalRenderHrtfSSE2@@UAEPAXI@Z` | Table 012bede0 slot 0 calls 00c70bb0 and conditionally frees the object via 00c3c370 when flags bit 0 is set. |
| 00c70bc0 | `?ClearFilterHistory@CSalRenderHrtfSSE2@@UAEXXZ` | Table 012bede0 slot 1 clears the previous 64 samples below the aligned audio pointer with SSE2 stores. |
| 00c70e50 | `?Process@CSalRenderHrtfSSE2@@UAEXPBFAAY03PAH@Z` | Table 012bede0 slot 2 mixes 128 samples to four outputs, crossfades the two filter sets on change and saves the previous 64 samples. Signature from SDK and CSalRender.h. |
| 00c71210 | `?SetGain@CSalRenderHrtfSSE2@@UAEXMPBM_N@Z` | Table 012bede0 slot 3 compares gain and two channel levels before calling UpdateFilters at 00c71120. |
| 00c71270 | `?SetPosition@CSalRenderHrtfSSE2@@UAEXMMMMPBM_N1@Z` | Table 012bede0 slot 4 looks up a directional filter pair at 00c400d0, computes front and rear gains and calls UpdateFilters at 00c71120. |
| 00c71120 | `?UpdateFilters@CSalRenderHrtfSSE2@@AAEX_N@Z` | Both gain and position setters call this private method to update two current or pending filters under the renderer lock via 00c70f80. |
| 00c70f80 | `?Params3DInit@CSalRenderHrtfSSE2@@AAEXPAUFilterHrtfSSE2@@MPBUFirFilter@@@Z` | Called twice by 00c71120, sets gain, delay and coefficient rows via 00c7ba00. SDK Params3DInit takes FilterHrtfMMX*, float and const FirFilter*. |
| 00c7ba00 | `_sse2FirInitScale` | 00c70f80 passes a 25-tap filter, phase, output and gain. Same reverse scale by 32768 as SDK mmxFirInitScale (57 taps in SDK), with eight phases and 41-short stride. SSE2 spelling inferred from this twin and SDK module name. |

## Checks and blockers

The 22 decisions passed against 47 pending ledger entries at the base and 42 entries at e93d723b189456782dec0ed8fb84b1af8589651d. All 35 owners were free at both checks. No owner source or test changed between these checks. Strict recheck with includers gave four MATCH and 31 RELOCATION_MATCH results, all with passing tests. Six inline copies and eight cleanup rows include 00c55270 and must travel with it.

The stock vtgate2 lookup relies on RTTI. It reported eight missing tables across six objects before the edits and eight after them, including two local reference classes. Each report ends in GATE2 BAD. Changing the names changes those lines. This fails the identical-verdict rule and does not qualify for an improvement-only VT_ACCEPT. The class names and table bindings must change together.

The two deleting destructor fixtures at 00c70a30 and 00c71400 also emit 18-byte pick-any constructors while the matching homes emit 167-byte strong constructors. The COFF comparisons returned DIFFERENT for each constructor pair. Both deleting destructor COMDATs compare IDENTICAL to their respective copies in 00c70120 and 00c70b00. That gives a possible shared translation unit for each pair after the virtual table checks are resolved. No exception or debt booking is requested.
