# NFB19 stage (cumulative overlay of the SalSw wave, PRIORITY nfb6) -- resume point

FABLE_ROOT = wt_BEH69 at cbf7f3fdea (main HEAD is now 998c92eac3 with all five NFB19 runs landed; base the next runs on it, see runs/rmbuf/README.md for the method) (has slotleaf / slotleafb). Overlay `stage/HEADERS/`: only engine/CSalVoice.h differs from $W
(R-NFB4-1 opt-in FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER, ppid-proven by NFB18; no run uses it yet). CSalSw3DVoice.h / CSalSwBuffer.h in it equal $W.
x/refgraph.tsv regenerated at cbf7f3fdea: only the 16 slotleaf selves changed v NFB18's; every code ref / witness column is identical, so NFB18's CUTS hold.

| step | rows | state |
|---|---|---|
| slot36 | 0x00C3F450 IsCreated, 0x00C3F460 SetBuffer | LANDED (in main at 998c92eac3) |
| bufdef (B) | 4 CSalSwBuffer definers + 8 binder ports | LANDED (in main at 998c92eac3) |
| queue (Q) | 3 queue/source definers + 3 binder ports; opt-in FABLE_RETAIL_CCODABUFFERQUEUE_GETPLAYBUFFER | LANDED (nfb19c) |
| setplay (S) | 0x00C59880 SetPlayBuffer + binder 0x00C5A2E0 (using-declaration view for the protected call) | LANDED (HEAD 4c87f8351c) |
| rmbuf | 0x00C44270 RemoveBuffer (R-NFB19-1) + Advance 0x00C44320 re-port; opt-in FABLE_RETAIL_CCODABUFFERQUEUE_REMOVEBUFFER | LANDED (HEAD 998c92eac3; main also deleted the stale ?Release@CItem@@QAEXXZ 00c3c5f0 00c44270 line) |
| R-NFB4-4 0x00C3E4C0 | probe: retail's 7 bytes need the NF404 opt-in FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR; the SDK has the dtor as a pick-any COMDAT in SalPlatform / SalSw3DVoice / SalSwBaseVoice.obj | R-NFB19-2 ACCEPTED (closes R-NFB2-3); run not started, plan below |
| 03 statics + forced flips + ctor | as NFB18's table (nfb18/stage/README.md); the atexit thunks 0x0122AE40 / 0x0122AE50 jump to 0x00C3E4C0, so they wait on R-NFB19-2 (the rest of step 03 can be staged meanwhile: R-NFB2-3 allows staged ??1CSalSwBuffer bindings); the static respells (0x0143BF68 g_mixRing / 0x0143BF88 g_monoRing -> the SDK statics, R-NFB2-2) touch every bufdef binder again (they cast those statics) | not started |
| B regrade (read-only) | 0x00C5B7C0, 0x00C724F0 at HEAD 998c92eac3 | DONE: RELOCATION_MATCH / MATCH PASS strict + non-strict, with and without the stage overlay; only the accepted GetDesc alias warning (evidence/B_regrade/) |
| 04 / 05 / 06, 0x00C5ACB0, g_OpenAL, slot 19 | NFB2's order | not started |

## Resume notes
- Tools: $A/tools (mkrun.sh, grade_run2.sh, gates.sh, bindiff.sh, trkrun3.sh <label> <runs...> (stacking), wit.sh, after2.sh <run> [prior runs],
  ppid.sh (MACRO=...), lcall.sh, purity.sh, passchk.py <run dir>). x/refgraph.tsv is the closure oracle (code refs + witnesses at cbf7f3fdea).
- Binder-port lessons: an inline forwarder in a row-local helper class is emitted as a COMDAT by VC7.1 (made-up symbol); use a using-declaration
  view for protected base calls. Stand-in statics / classes the unit does not respell stay (casts), so their mangled names do not move.
- 0x00C3C5F0: the stale CItem binding is deleted (F-NFB19-1 resolved); its CReferenceLease / CSoundBuffer spellings remain, outside the wave.

## Next: run e4c0 (R-NFB19-2, coordinator 2026-12-09), base origin/FullDecomp HEAD (998c92eac3 or later)
- **Self.** 0x00C3E4C0 becomes `??1CSalSwBuffer@@UAE@XZ`.
  - Row: `#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR`, `#include "engine/CSalSwBuffer.h"`, `CSalSwBuffer::~CSalSwBuffer() {}`. Probe source:
    x/probe_e4c0/00c3e4c0.cpp. It needs no new header shape.
  - Descriptive line, basis `one-source:gamecoda-sdk (inline pick-any dtor)`. It REPLACES any line for 00c3e4c0.
  - The COMDATs ??1 / ??_G / ??_7 CCodaObjectBase are accepted as pick-any symeq copies. Book them as T3 debt (as the NF404 rows do); they
    must stay EQ in pk_all.
- **Binders.** 7 referencers spell the new self (ICF rule: one self, with binders). There are no reloc_bindings lines on 0x00C3E4C0 at
  998c92eac3, so add the witness lines the derive asks for.
  - 0x00C5D0C0 (`?VecDel@T@@`, calls `T::Dtor_00c3e4c0`). It is really ??_GCSalSwBuffer, but keep its self in this run.
  - 0x0122AE40 / 0x0122AE50: atexit thunks on g_AutoTinyThunkObject_0143bf88 / _0143bf68 (`Invoke_00c3e4c0`). Port the call through a cast to
    CSalSwBuffer. The statics' respell is step 03.
  - Funclets 0x01215208 / 0x01216168 / 0x012161F8 / 0x012162F8 have no code of their own: they `#include` their parents 0x00C3F490 / 0x00C55130 /
    0x00C555E0 / 0x00C5B1A0. Those parents' member dtors (stand-in CAudioRingBuffer etc.) are what emit the call. Porting them means the
    member at +0xB4 / +0x1F0 becomes engine/CSalSwBuffer.h's class, or a cast.
  - That overlaps step 03's ctor/dtor rows, so do e4c0 together with step 03's ctors, or first with minimal member-dtor ports.
- **Optional follow-up.** Respell 0x00C3C840 `??_GCVtable_012b5868@@UAEPAXI@Z` to `??_GCCodaObjectBase@@UAEPAXI@Z` (SDK one-source, descriptive
  line) in a small run of its own. Its bytes equal the probe's ??_GCCodaObjectBase.
