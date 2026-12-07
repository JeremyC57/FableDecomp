# runs/f5 (DEF50): F49-5, three row-local Def ??_G rows store the vftable through the inline ~CDefPointeeBase instead of the made-up ?g_vtbl@@3HB

Rows: 0x004E3210 (CMultiStaticMeshDef), 0x004E32F9 (CSoundAtmospheresDef), 0x004E4552 (CClockDef). Selves unchanged (row-local free
functions; the PDB `??_G<Class>@@UAEPAXI@Z` respell needs the full header port, see below). No table change, no tracker move.

- Landing def49 sm deleted `?g_vtbl@@3HB 01230ba0` (its only table line, a made-up binder). These rows referenced it.
- Port: `#include "engine/CDefPointeeBase.h"` (FABLE_RETAIL_DEF_CLASS_BASE) and
  `reinterpret_cast<CDefPointeeBase*>(def)->CDefPointeeBase::~CDefPointeeBase();` in place of the made-up vftable store and the row-local
  `CResource::~CResource()` call. VC7.1 /Os expands it to retail's `mov [esi],??_7CDefPointeeBase@@6B@ ; call ??1CResource@@UAE@XZ`
  (0x01230BA0, bound by 0x0042D910; 0x009FC550). The local CResource class is gone (the header's is used). The /Os pragma follows the
  include, so the emitted `??_GCDefPointeeBase@@UAEPAXI@Z` keeps retail's /O2 body (pk EQ at 0x0042D9A0).
- Each row now gets a `// Leaf:` line (its landed self).
- Tests unchanged (self-contained replicas).

## Gates (evidence/)
- Grades: 3/3 RELOCATION_MATCH PASS non-strict and strict headers + strict leaf (HEAD strict: HEADER_POLICY, the local CResource).
- relsym 0 problems; ppcheck same; pk_all: 0 NEQ; gained `??_GCDefPointeeBase` EQ 0x0042D9A0 and `??1CDefPointeeBase` NOADDR.
- vtgate2: OK new and HEAD. R52-1: 0 LNK2005 for the new objects both orders, and with the owner 0x0042D910's object (LINK_R52_with_0042d910.txt).
- R41-1: no binding or header change. Tracker 0 moves; witness: every table line of the rows reproduced.

## Held (HELD.tsv)
0x004EBA84 / 0x004E281F / 0x004E5EEC (CAnimatingObjectDef / CHeroSuitDef / CTrapDef): the same edit grades RELOCATION_MATCH non-strict, but
strict headers reject the row-local class where engine headers exist. Their full port (engine header, implicit dtor chain as sm's
0x00454647, PDB `??_G<Class>` self) calls the +0x28 member dtors by their STL spellings, whose targets have made-up selves today
(NAME_FIXES.tsv); that is a respell chain of its own.
