# nf505 HS2 (2026-11-29): 0x00AEDDC0 CParticleEmitter::SetPosition into NParticleEngine (R505-3)

The scope route also re-scopes the local model's inline `IsEmitter2D` COMDAT. That COMDAT is NOADDR, is referenced only by `.debug$F`, and is in no PDB set; HEAD carries it unscoped. R505-3 accepts this as not worse, and the accessor is booked as debt by class.

- **Census, unscoped:** 61 rows compiled at HEAD (0 missing objects): the includer closure of engine/CParticleEmitter.h, plus every row or test naming both SetPosition and CParticleEmitter. No old-spelling reference outside the row, and no definition of the new spelling outside it. Seven callers already reference the new spelling: 0x006DFFB0, 0x006E0230, 0x006E0500, 0x006E1620, 0x00AEABE0, 0x00AEB600 and 0x00AEB6D0.
- **NF505's gates (HS/evidence):** vland PASS, strict PASS, name gate and census PASS; pk 3 copies, 0 NEQ, at HEAD and new.
- **Run folder:** `head/payload.json` built from `orig/rows/` (equal to HEAD, RHP10-9); RESULTS flipped HOLD -> ACCEPT under R505-3.
- **Catalog:** Module NParticleEngine::CParticleEmitter. Tracker: exactly 0x00AEDDC0 split_fixable -> agree_pdb.
