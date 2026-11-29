# HP12 landing (2026-11-29): 8 rows in 3 runs, no header changes

The hand-back is in `pending/2026-11-29_hp12_handback/`. Rulings RHP12-1..5 are in BRIEF_NF_BATCH.md. The batch dirs
`2026-11-29_landing_hp12_{csurface,celr_render}/` point here.

## Landed (land_scripted, 0 held)
- **hp12_cgst (5 one-row units):** HP11's out-of-shape CGameScriptThing rows, each self now its `@CGameScriptThing@@` PDB override.
  - 0x008D0C50 / 0x008D0E00: local polymorphic CScriptThing onto the NSCRIPT branch (port_lcst.py).
  - 0x008D2610: int -> EHeroAbility (R489-3).
  - 0x008D04E0 / 0x008D0730: single-row shapes with helpers written out at each call.
- **hp12_csurface (Option S unit):**
  - The owner 0x009F2E20 moves from its local `class CSurface` to engine/CSurface.h's retail branch (`FABLE_RETAIL_CSURFACE_ASSIGN`)
    and holds Uninitialise then operator= in retail order.
  - The thin row 0x009F2E70's self is `??4CSurface@@QAEAAV0@ABV0@@Z`.
  - T3 nf303 is about the stand-in binder line, which the unit does not touch; it was pulled for the run and restored, and the queue
    ends byte-identical.
- **hp12_celr_render:** 0x00B6B0B0 `?Render@CEngineLandscapeRenderer@@UAEXABVCEngineComponentRenderParams@@@Z`, slot 4 of 0x012A2B54
  (RHP12-4).

## Gates
**HP12's:**
- leaf raw-equal; DEF / UND exactly old self -> PDB self;
- vland HEAD and new, strict on and off, not worse (0x009F2E20 HEADER_POLICY -> PASS);
- callee pairs unchanged; `.drectve` equal;
- old-spelling census clean; definer links 0 added.

**The coordinator's:**
- **Staleness:** no overlap with NF506's rows; no NF507 lock on the 8 rows, 0x0082CD00 or 0x004C7E50. HP12's claim was closed, and
  its 8 locks released, before the run.
- **csurface plant (RHP12-5):** stated +2, measured +1. HEAD's link output already shows `DUP ?Uninitialise@CSurface@@QAEXXZ
  009f2e20.obj 009f3230.obj`, so the missing duplicate is at HEAD. The new set also has one fewer duplicate than HEAD (the stand-in
  `CSurface_Methods::Uninitialise` pair goes).
- **s_unit_check:** expected 241 units with the new one, 0 failed; measured 241, 0 failed. The csurface unit is OK with DEF checked.
- **pk_all** on all 8 landed objects: 0 NEQ. The strict-debt rows (0x008D04E0, 0x008D0730, 0x008D0C50, 0x008D0E00, 0x00B6B0B0)
  therefore pass R502-2.
- **Tracker** (against the run after NF506 F2):
  - the 5 CGST rows and 0x00B6B0B0 go rtti_identified -> agree_pdb;
  - 0x009F2E70 narrows (3 -> 2 spellings, still split_fixable) because its binder 0x0082CD00 still binds `SMember10_14`;
  - 0x009F2E20 and the Swizzle twins are unchanged (RHP12-1).
- **Re-witness (witness501):** 6 RELOCATION_MATCH, 2 MATCH; their 5 table lines reproduce; 0 missing.

## Debt and holds
- **Debt (DEBT_BY_CLASS.tsv):**
  - strict-both rows (RHP6-1);
  - flat test copies (RHP11-3);
  - 0x008D0C50 / 0x008D0E00's inline GetName;
  - the CEngineLandscapeRenderer `??_7` definers (HP13 item 5);
  - the CSurface Uninitialise pick-any copies over the strong owner, at HEAD.
- **Holds (HOLDS.tsv):** 0x008D1B80, 0x008D1DD0 and 0x008D21B0. The return retype needs the 0x004C7E50 GetScriptThing unit (HP13
  item 3).
