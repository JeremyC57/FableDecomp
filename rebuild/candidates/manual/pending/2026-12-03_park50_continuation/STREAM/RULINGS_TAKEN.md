# RULINGS_TAKEN (P50STREAM) -- applied under the coordinator's "apply the closest written precedent, record it, keep going"

## RT-1 -- the owner-decided `CHandleBasedMemoryPool_012b4098` spellings are not a hold
Lines: name_gate FAIL `standin` / `split_unknown` at 0x00C28380 GetPointerFromHandle, 0x00C283C0 Lock, 0x00C283E0 Unlock (row 0x00C12E50)
and 0x00C28690 Free (unit pooled, row 0x00C265B0).
Why it is not a stand-in: owner decision 2026-10-31 (docs/journal/FINDINGS_LOG.md, "libpk pool naming decided (owner: 'choose how retail
does it')": retail cannot hold one mangled symbol at two addresses and the libpk copy has no RTTI or PDB name, so the libpk build is
`CHandleBasedMemoryPool_012b4098`; 34 rows respelled to it) and the shared header libpk/CHandleBasedMemoryPool_012b4098.h line 1-2. The
name_gate regex `_[0-9a-f]{8}` cannot know that decision.
Precedents: R-WFM4-4 (a)+(b) read per line (R-WM4TFM-1): each row spelling equals the landed self of its address character for
character (00c28380 self ?GetPointerFromHandle@CHandleBasedMemoryPool_012b4098@@QAEPAXJ@Z, 00c283c0 / 00c283e0 / 00c28690 selves the same
spellings), so the tracker reads no move and no new spelling; R-WM4EAX-1 keeps a landed `_<addr>` callee spelling when its fate is
already decided (there: queued; here: decided by the owner, which is stronger).
What I override: R-WM4TFM-1's "no FAIL of any other kind remains" for these lines only, because the FAIL kind is an artefact of the regex,
not of the name. The 0x00C28380 split (binder 0x00C26240's ?Compute@SubObjectAt360) is pre-existing with an unchanged count. Each line has
a DEBT line. Reverse it at landing and the rows hold on these lines alone; nothing else depends on it.

## RT-2 -- unit load (0x00C27C10): a self respell onto the retail record type, with pre-existing callee FAILs kept
The port changes no byte and no callee spelling (leaf 296/296 raw EQUAL, the same 12 relocation symbols); it replaces the row-local packed
`Input` / `CPKVoiceParams` models with the shared headers, so the self becomes ?Load@CPKVoiceParams@@QAEXABVCEventPlayOptions@LHA@@@Z, the
spelling 0x00C12E50 binds (R-WFM4-4 (b) for NEW). name_gate 21 -> 18: the three removed are its own SHARED_HEADER_AVAILABLE x2 and
LOCAL_CLASS Input; the 18 left are the self split (binders 0x00C12D50 / 0x00C13310, count 3 -> 3) and the nine setter splits + eight
RELOC_NAMEs, all present at HEAD with the same spellings. Strict: RELOC_IDENTITY through those eight RELOC_NAMEs only (HEAD strict is
HEADER_POLICY).
Precedents: R-WM4EAX-1 (co-row port, leaf raw-equal, FAILs only pre-existing and fewer; strict improvement) -- it asks for "a split closed",
which this port does not do: I read the requirement as served by the split it makes closable (0x00C12E50's own Load line becomes debt
under (a)+(b) instead of a widening) and by R-P50EAX-1's DEBT branch (strict RELOC_IDENTITY only through pre-existing RELOC_NAMEs, 0 PDB
hits). Fallback if reversed: NEW binds the landed self `Load(const Input*)` through the HEAD header (a reinterpret_cast at two call
sites, same bytes) and this unit becomes FOLLOWUPS.
