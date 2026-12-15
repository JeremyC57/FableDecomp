# Advisor kit t06: 0x00994780 ~CFileDataInputStream tail-calls ~CBaseClassNonCopyable (port onto engine/CBaseClassNonCopyable.h)

Staged and gated; nothing landed. In-place change of one landed row (OWNERS.tsv); no new row, no table change.

## Finding (RULINGS A3.3, the pair crossing on 0x0099A2E0)
The census found 0x00994780 binding `??1CBaseClass@@UAE@XZ` at 0x0099A300, where the table has it at 0x0099A2E0. Two sources:
- **Retail RTTI:** CFileDataInputStream -> CDataInputStream -> CDataStream -> CBaseClassNonCopyable -> CBaseClass (`rtti_bases.py`
  over Fable.exe), so ~CDataStream ends in ~CBaseClassNonCopyable.
- **Landed rows / PDB order:** 0x0099A300 is the landed self `??1CBaseClassNonCopyable@@MAE@XZ` and 0x0099A2E0 `??1CBaseClass@@UAE@XZ`
  (both 7-byte bodies that store the CBaseClass vptr 0x01231710); Ego_r orders ??0 / ??1CBaseClass, then ??0 / ??1CBaseClassNonCopyable.

The row's local CDataStream derived from CBaseClass, so the tail call to 0x0099A300 carried ~CBaseClass's name. The other half of the
crossing (0x00918150 binding `??1CCharString@@QAE@XZ` at 0x0099A2E0) is a stand-in helper row that needs an identity rework, not a
respell; it is an audit line with its fix described (t03).

## Change
`#include "engine/CBaseClassNonCopyable.h"` and `class CDataStream : public CBaseClassNonCopyable` (the shared header, so the row loses a
modelling error rather than gaining a local stand-in), plus the identity comment. Bytes unchanged; the tail call is respelt
`??1CBaseClass@@UAE@XZ -> ??1CBaseClassNonCopyable@@MAE@XZ` (`RENAME.tsv`). Measured before staging: objeq_rename HEAD v new PASS.

## Gates and landing
As t04 (`land_check.sh`, last line `T06_GATES_PASS`; the owner is in `HDR_AS_HEAD.txt`, its other local models as at HEAD; its `// Leaf:` line now carries the full self `??1CFileDataInputStream@@UAE@XZ` (HEAD's truncated `??1CFileDataInputStream@` fails strict leaf); results `logs/land_check.log`). Independent of t01 / t02; lander call as t04 with `t06`.
