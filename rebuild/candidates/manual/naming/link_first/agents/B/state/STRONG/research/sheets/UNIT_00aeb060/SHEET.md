# UNIT_00aeb060

## Names
- All six names are right at HEAD. What changes: 00aeb600 and 00aeb6d0 call a private CEmitterPointer and a global CParticleEmitterList; they call CCountedPointer<CParticleEmitter> and NParticleEngine::CParticleEmitterList::Insert afterwards.

## Rows to edit (symbols, recipe path and opt-ins: rows.tsv)
- 00aeb060 (draft, NOT compiled: /opt/fable_lane/sr/sheets/UNIT_00aeb060/src/00aeb060.cpp): owner of the unit: use the draft (Insert, CreateInterpolatedEmitter, CreateEmitter, Create2DEmitter).
- 00aeb600 (draft, NOT compiled: /opt/fable_lane/sr/sheets/UNIT_00aeb060/src/00aeb600.cpp): thin row, use the draft.
- 00aeb6d0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/UNIT_00aeb060/src/00aeb6d0.cpp): thin row, use the draft.
- 00aeb790 (draft, NOT compiled: /opt/fable_lane/sr/sheets/UNIT_00aeb060/src/00aeb790.cpp): thin row, use the draft; at HEAD it holds its own strong copy of Insert.

## Headers
- No header edit.

## Settled: do not decide again
- Option S unit, owner 00aeb060. 00aeb790's strong copy of Insert (body IDENTICAL) is allowed only as a member of the unit; that is what the thin row makes it.
- The two smart-pointer homes are not edited, so rule 3 does not ask for their 25 other landed emitters.

## Read or inferred
- Read: the four hand-off texts (identical apart from the Leaf line), HEAD sources, opt-ins of all emitters. All four functions graded RELOCATION_MATCH, 0 differing copies (3 each at HEAD in 00aeb600 and 00aeb6d0).

STATUS: READY (thin files are in src/)
