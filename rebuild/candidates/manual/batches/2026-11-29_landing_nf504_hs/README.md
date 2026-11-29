# NF504 hs landing (2026-11-29): 4 CParticleEmitter rows through the scope route

None of NF503's 6 HEADER_SCOPE rows includes engine/CParticleEmitter.h, so HP9's NParticleEngine opt-in could not apply. R504-9: gen502's
scope route stands in for it (precedent 0x006E1B40). 4 land; 0x00AEDDC0 (census TOO_MANY) and 0x00AEE940 (clang) are NF505's.

- Rows: 0x00AED010 IsVisible, 0x00AED140 ClearAllParticles, 0x00AED1E0 ClearAllDecals, 0x00AED250 EnterTimelineEnd, each now
  `...@CParticleEmitter@NParticleEngine@@...`.
- **Coordinator:**
  - vland 4 / 4 (1 MATCH, 3 RELOCATION_MATCH);
  - defcheck absolute: no bad callee;
  - pk: no NEQ copy in any of the 4 objects (R502-2 met);
  - strict HEADER_POLICY on both sides, booked as debt by class (R504-9);
  - 3 Module relabels to NParticleEngine::CParticleEmitter (0x00AED010 already had it).
- **Tracker** against the d1 landing: exactly the 4 split_fixable -> agree_pdb.
