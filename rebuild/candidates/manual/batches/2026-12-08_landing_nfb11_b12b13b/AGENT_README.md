# b12b13b (NFB11) -- acctB_b12b13 line 2, second DisplayProgress binder

Row: 0x00991C10 CASoundManager::RegisterAtmosSoundBank (A row, not in UNMATCHED_ROWS; orig/ equals main). Graded with the main-header
overlay x/mainhdr, refreshed after the shape / ambcube / b12b13 landings. No header changed.
- The global stand-in `void __fastcall DisplayProgress(const CCharString&, float, bool, bool)` is replaced by `#include "engine/NProgressDisplay.h"`,
  and the call becomes `NProgressDisplay::DisplayProgress("Register Atmos Sound Bank", -1.0f, false, false)`.
- TABLE_CHANGES: delete `?DisplayProgress@@YIXABVCCharString@@M_N1@Z 009e9f40` (witness 00991c10). This line was checked to still exist in main.
- Grades: non-strict RELOCATION_MATCH PASS in runwork and in the after sandbox. Strict is HEADER_POLICY, the same as HEAD: the row keeps local
  models of shared classes. Ruling R-NFB11-3 covers this, with b12b13.
- relsym 0; pk_all 2 EQ, no NEQ; ppcheck same; vtgate2 OK; purity genuine; HEAD test PASS; lcrest PASS.
- Held: 0x00A25530 C3DMeshInfo::GetMeshStats. The same swap grades RELOCATION_MATCH PASS non-strict, and the draft is kept at
  x/held_00a25530/00a25530.cpp. But the row is held by T3 access1 / access2 / nf317 / nf321: its pending const (QBE) self respell depends
  on BeginLoadingStats nf314. With it out, 0x009E9F40 keeps one stand-in binding, `?DisplayProgress@@YIXABVCCharString@@_NM1@Z`
  (00a25530), so the tracker shows no move.
