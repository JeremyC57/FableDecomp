# run vs1 (agent NFB32, 2026-12-09): three no-caller virtual slots of the OpenAL platform onto ?...@CSalOpenAL (3 rows, self-only)

**Needs at landing:** HEADERS/engine/CSalOpenAL.h (B's header; +18 lines v run stop's header, +42 v main 314484b834; 0 removed or
changed; one new default-off macro `FABLE_RETAIL_CSALOPENAL_VIRTUAL_SLOTS`), relabel 3, DESCRIPTIVE_NAMES 3 (each replaces the row's
`style` line), self_symbols by the lander. TABLE_CHANGES, HAND_TABLE_CHANGES, CATALOG_CHANGES, T3_PULL, EXPECTED_MOVES are empty.
**Base:** wt_BEH69 = main 314484b834, stacked on run stop (header only). Land after stop, or rebuild HEADERS from the new base (the
add is evidence/HEADER_DIFF_v_stop.txt).

| row | slot | self (old -> new) | basis |
|---|---|---|---|
| 0x00C55D70 | 7 | `?SetDistanceExponent@CAudioContext@@UAEXJ@Z` -> `?SetHeadroom@CSalOpenAL@@UAEXH@Z` | one-source:gamecoda-sdk (SDK instruction sequence, 40 / 40 bytes) |
| 0x00C55FE0 | 10 | `?SuspendContext@CAudioContext@@QAEXXZ` -> `?ProcessStart@CSalOpenAL@@UAEXXZ` | slot-position (SDK 2.10 fork; body differs) |
| 0x00C56020 | 11 | `?ProcessContext@CAudioContext@@QAEXXZ` -> `?ProcessEnd@CSalOpenAL@@UAEXXZ` | slot-position (SDK 2.10 fork; body differs) |

None has a retail call site; each is referenced once, from vftable 0x012B8C18 (evidence/CALLERS.txt has the slot dump).

## Names (inferred, not proven)
- SetHeadroom: the SDK body bounded to the row (10 / 10 instructions, 0 structural). The stand-in read it as a distance exponent.
- ProcessStart / ProcessEnd are NOT the SDK instruction sequence: retail has one more store each (the suspended flag +0x1B0, i.e.
  the bodies of B's private inlines Suspend() / Resume(), which the rows now call). The names rest on the slot position (10 / 11 of
  the SDK `??_7CSalOpenAL@@6B@`, in a table whose slots 3-5 and 7-9 are SDK-identical bodies) and the otherwise equal body. I used
  the existing basis keyword `slot-position (SDK 2.10 fork; body differs)`; say if these should be held instead.

## Header (B's engine/CSalOpenAL.h; add-only, default off; one macro)
`FABLE_RETAIL_CSALOPENAL_VIRTUAL_SLOTS` (needs FABLE_RETAIL_CSALOPENAL_CREATE_VOICE): declares the remaining six virtuals in SDK order
after Create3DVoice (CreateReverb, SetHeadroom, EAXSet, EAXGet, ProcessStart, ProcessEnd: slots 6-11; EAXSet / EAXGet are for run
vs2, CreateReverb for the vftable cut), and names `m_fHeadroomGain` +0xF8 where FABLE_RETAIL_CSALOPENAL_ALC_QUERIES lays the device
slot out (splits NFB31's `Opaque0f4[8]`, wrapped unchanged in `#else`). No line B wrote is wrapped. The member name is the one B's
DIMENSION_PARAMS_PASS31 branch gives the same slot. Proof: logs/ppid.txt (41 includers `same`; control: run rows DIFF),
evidence/B_ROWS_REGRADE.txt (38 of 38 PASS ns and strict, sandbox root, no overlay).
`CSalBaseReverb` is only forward-declared by the macro (SDK return type of CreateReverb; no row uses it yet).

## Not clean / inferred
- Tests are the HEAD standalone tests, unchanged, PASS; they still spell their local model `CAudioContext`.
- The virtuals are declared on CSalOpenAL itself, as NFB28's CREATE_VOICE did; the SDK declares ProcessStart / ProcessEnd on CSalHw
  too (?ProcessStart@CSalHw@@UAEXXZ exists). No row emits the vftable yet, so this is not tested here.

## Gates
evidence/GATES.txt.
