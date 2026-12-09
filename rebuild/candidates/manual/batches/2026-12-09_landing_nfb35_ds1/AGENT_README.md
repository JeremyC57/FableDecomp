# run ds1 (agent NFB35, 2026-12-09): DS output cut 1 of 3 -- the seven SDK-identical CSalOutputDs slot bodies on the NEW engine/CSalOutputDs.h, + one datum binder

**Needs at landing:** HEADERS/engine/CSalOutputDs.h (a NEW file; the coordinator checks that B's branch has no file of that name: RN-NFB33-4).
TABLE_CHANGES: 2 deletes + 2 adds (the two DirectSound GUID data change from a C++-linkage stand-in spelling to the dsound.h C spelling).
7 self respells (SELF_SYMBOLS.tsv has 8 lines, one unchanged), relabel.tsv 7 lines, 9 descriptive lines (7 rows + 2 data, replacing the old lines by address).
No T3 pull, no catalog flag change. **Base:** wt_BEH69 = main 005cac7000, no stack. Runs ds2 and ds3 carry the same header file, byte for byte.

| row | self (old -> new) | change |
|---|---|---|
| 0x00C56F70 | `?OpenDevice@CDSoundStreamBuffer@@UAE_NPBUGUID@@PAX_N@Z` (source leaf) -> `?Create@CSalOutputDs@@UAE_NPBU_GUID@@PAUHWND__@@_N@Z` | on the header; binds `_CLSID_DirectSound` / `_IID_IDirectSound` |
| 0x00C57010 | `?ReleaseVolume@CSoundDevice_00c57010@@QAEXXZ` -> `?Release@CSalOutputDs@@UAEXXZ` | on the header |
| 0x00C57040 | `?ReleaseBuffer@CSoundBufferOwner_00c57040@@QAEXXZ` -> `?ReleaseBuffer@CSalOutputDs@@UAEXXZ` | on the header |
| 0x00C57070 | `?IsChunkReady@CDSoundStreamBuffer@@QAE_NXZ` -> `?FrameIsReady@CSalOutputDs@@UAE_NXZ` | on the header |
| 0x00C570D0 | `?LockChunk@CDSoundStreamBuffer@@UAEPAXXZ` (source leaf) -> `?FrameLock@CSalOutputDs@@UAEPAXXZ` | on the header |
| 0x00C57110 | `?UnlockChunk@CDSoundStreamBuffer@@UAEXPAX@Z` (source leaf) -> `?FrameUnlock@CSalOutputDs@@UAEXPAX@Z` | on the header |
| 0x00C56D50 | `?Get@T@@QAEHXZ` -> `?GetMinBufferSamples@CSalOutputDs@@UBEIXZ` | on the header (out-of-line definition) |
| 0x00C53260 | unchanged `?Initialise@CDirectSoundDevice@@UAE_NPBUGUID@@PAX_N@Z` | binder port, not in the brief's 18: its two GUID externs get C linkage, so 0x012AC6D4 / 0x012AC644 keep one spelling each; full Leaf line |

## Header (new): engine/CSalOutputDs.h
`class CSalOutputDs : public CSalOutput` and `class CSalOutputDsReverb : public CSalOutputDs`, under
FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23 (the retail slot 4 of B's CSalOutput), as engine/CSalOutputMM.h / CSalOutputNull.h are.
It includes engine/CSalOutputKS.h, rebuild_abi.h and engine/DSound3D.h unchanged and declares the dsound.h / objbase.h pieces the 17 rows
need (IDirectSound, IDirectSoundBuffer, IDirectSound3DBuffer, IKsPropertySet, DSBUFFERDESC, flag constants, four C-linkage GUIDs, three
ole32 imports). Member order is retail's (m_pDsBuffer +4 ... m_outputFrameSize +0x14): **verified** by the eight SAME compiles here and
the ten of ds2 / ds3. Differences from the SDK, each commented in the file: the member order; CreateDSBuffer has retail's three
parameters (ds2); CSalOutputDsReverb overrides the retail-only slot 4 (ds2); GetMinBufferSamples is declared, not an in-class inline.

## Names
Seven SDK names (one source: GameCODA SDK 2.10 SalOutputDs.obj; DESCRIPTIVE_NAMES basis one-source:gamecoda-sdk). The two data lines
(basis one-source:sdk, dsound.h) replace the old `style` lines of the stand-in spellings.

## Not clean / inferred / for the coordinator
- RN-NFB35-1: 0x00C53260 is one row beyond the brief's 18 (found by the witness stage: without it the two GUID data would carry two
  spellings each). Default: accept; to drop it, remove its row, the two deletes and the two descriptive data lines (the two adds stay, and
  0x012AC6D4 / 0x012AC644 then have two spellings each).
- 0x00C53260 keeps its row-local class and COM models and its descriptive self (CDirectSoundDevice): only the two extern lines changed.
- GetMinBufferSamples: the SDK defines it in the class body; the header declares it and the row defines it out of line (same symbol and bytes).
- Parameter and local names in the rows are mine (the SDK CodeView was read for types and members only).
- Tests unchanged (HEAD standalone tests; they model the functions with their own structs).
- relsym shows the two C spellings as unbound because it reads the worktree table (the run adds them).
## Gates
evidence/GATES.txt.
