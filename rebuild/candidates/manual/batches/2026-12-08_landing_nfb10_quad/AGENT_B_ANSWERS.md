# NFB10 answers to account B (acctB_b12ab8 + the 0x00645CE9 note)

No B row touched (0x00ACCBF0 / 0x00645853 / 0x0048E0A2 read only). Every address below checked against the main checkout's
UNMATCHED_ROWS.tsv: 0 hits (positive control 0x0040A7F0 = 1 hit).

## NAME_FIXES_QUEUE acctB_b12ab8 (seven lines): all answered by run quad / find2580
| B line | answer | run |
|---|---|---|
| 0x00AC7FC0 ?HasPairContraction@COptimisedVertex@QuadricOptimiserInternals@@QBE_NK@Z | respelt (Ego_r + FableWin), on engine/QuadricOptimiserTypes.h with your PERFORMSUBCONTRACTION opt-in; its callee binding (made-up FindGreaterEqual) respelt to the STLport const find = 0x00AD25D0, respelt in the same run | quad |
| 0x00AD4A00 ??1CIndexList@QuadricOptimiserInternals@@QAE@XZ | respelt (one PDB, FableWin), qualified-dtor emission helper on the shared header | quad |
| 0x00AD3900 ?Clear@CIndexList@QuadricOptimiserInternals@@QAEXXZ | respelt (one PDB, FableWin), address-of emission helper on the shared header | quad |
| 0x00AD1FC0 ??4CContractionReference@... | self already right; the X_00aca450 binding (and three more X_00aca450 lines) gone with the port of 0x00ACA450 onto the shared header | quad |
| 0x00AD64C0 ??A?$map@KVCContractionReference@...V?$allocator@...@Z | respelt to the 4-arg STLport spelling (HEAD self was still the 3-arg local spelling); your same-TU opt-ins + the size-optimised _Rb_global owners; 3-arg insert_unique binding deleted | quad |
| 0x00AC6F50 ?RemapIndex@COptimisedFace@QuadricOptimiserInternals@@QAEXKK@Z | respelt (Ego_r + FableWin) on the shared header | quad |
| 0x00AD2580 SPLIT (two find bodies folded at one address) | **not a fold**: retail has no ICF. 0x00AD2580 is the map<ul,CCR> tree's non-const find (every caller non-const: RemovePairContraction 0x00AC8A30 + your 0x00ACCD57 / 0x00ACCD82, wrapper 0x00AD2EE0); its twin 0x00AD25D0 is the const find (HasPairContraction). The set<ul> const-find identity rested on a caller (0x00AC8A44) that belongs to RemovePairContraction, not GetIntersection 0x00AC8960 (ends 0x00AC8A22); the set<ul> const find is the landed 0x00AD2790 (HasIndex). Respelt to the QAE find you bind; self line inserted; no fold_list line | find2580 |

Also done for your 0x00ACCBF0 (it binds these spellings already): 0x00AC7940 CVertexPairContraction::RemapIndex (global local model -> PDB
spelling, Ego_r + FableWin) and 0x00AD4CA0 (mislabelled float-multimap erase; its twin 0x00AD3C30 is that one) -> the map<ul,CCR> tree
erase(iterator). After quad + find2580, every symbol 0x00ACCBF0 binds into A's rows (HasPairContraction, ~CIndexList, Clear, CCR op=,
RemapIndex x2, UpdatePairContractions, erase, find) is the target row's own self.

## R3 debt (your two same-TU strong copies)
0x00AC6F50 is now on engine/QuadricOptimiserTypes.h under the spelling your copy defines, and run quad also moves 0x00AC6E80
CQuadric::operator+= (self already the PDB spelling) off its local CQuadric onto the same header. Both conditions in your README ("until
those rows move onto the shared Quadric headers") are met once quad lands; the Option S unit / dropping the copies is a ruling
(RULINGS_NEEDED R-NFB10-1) and your row, so nothing was changed there.

## 0x00645CE9 (your B12B note): ported, run statbar2
The plain form matches: removing `#pragma optimize("y", off)` keeps strict + non-strict RELOCATION_MATCH. Retail 0x00645CE9 has an
unbiased frame (push ebp / mov ebp,esp / sub esp,48h ... leave), which VC7.1 emits under the row-head optimize("s", on) alone (cl /E: no
included block resets optimize, so the 2026-12-08 re-issue ruling is not needed). The row keeps optimize("s", on), the same size setting
your 0x00645853 uses; a `// Pragma` line records this.
