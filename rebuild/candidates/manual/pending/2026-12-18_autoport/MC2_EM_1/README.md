# MC2_EM_1: NParticleEngine::CPSCEmitterGeneric::Update 0x00B11C70 (+ the 0x00B10220 self respell)

Gated KIT_MC2_EM_1_GATES_PASS on origin/FullDecomp 75793d0ee5 (logs/land_check.log). Results:
- regrade 2/2 (the new row and the respelt owner 0x00B10220), strict headers + strict leaf;
- pk_all EQ 0, NOADDR 7, NEQ 0 (3 no-home inline copies listed, unreached: GFFloatToLongNear, GetParentEmitter, IsParticleCreationDisabled);
- 0 LNK2005 (row link and owner link);
- moves 2, expected 2 (00b11c70 - -> agree_pdb; 00b10220 agree_unverified -> agree_pdb).

## The row
- 0x00B11C70 ?Update@CPSCEmitterGeneric@NParticleEngine@@UAEXAAVCParticleSystem@2@ABV?$CParticleUpdateParameters@KK@2@AA_N@Z, 1603 B,
  RELOCATION_MATCH at default flags, test PASS. FableWin.pdb + Ego_r.pdb; the CPSCBase::Update slot of the vtable (ptr 0x012A0050).
- Body: the fourteen quantised decodes of the landed sibling GenerateParticle 0x00B10B10 (same helpers; retail runs all of them, only
  timeline / start time / particles per second are used), then the start delay, the tick-0 burst, rate-based GenerateParticle calls and
  the CalcIsFinishedGeneratingParticles test. No lever, no Inline-budget line.
- Shape: the timer step is one `!UseEmitterTimelineSecs || t < timeline` condition (retail's duplicated increment, memory `inc` on one path,
  register on the other); the random seed is fetched into a local before GFRandom (load order at 0x00B121B5).

## Header opt-ins (guarded, add-only, no layout change)
- engine/CPSCEmitterGeneric.h FABLE_RETAIL_CPSCEMITTERGENERIC_UPDATE: the virtual Update and the private CalcIsFinishedGeneratingParticles
  (`ABE`, FableWin.pdb / Ego_r.pdb).
- engine/CParticleUpdateParameters.h FABLE_RETAIL_CPARTICLEUPDATEPARAMETERS_GETUPDATEPARAMDESC: GetUpdateParamDesc (out of line 0x00B15B50).
- engine/CParticleEmitter.h FABLE_RETAIL_CPARTICLEEMITTER_ISPARTICLECREATIONDISABLED: the inline PDB accessor for bit 6 of +0x40.

## Respell folded in (spelling only, bytes unchanged)
- 0x00B10220 was landed under the file-local `?CalcIsFinishedGeneratingParticles@CPSCEmitterGeneric@@QBE_NXZ` (a local struct, no
  namespace). Both PDBs spell `?CalcIsFinishedGeneratingParticles@CPSCEmitterGeneric@NParticleEngine@@ABE_NXZ`, which Update calls, so the
  row is retyped onto engine/CPSCEmitterGeneric.h (LifeTimer, UseEmitterLifeSecs, EmitterLifeSecs: the same offsets and bits); it stays
  RELOCATION_MATCH 148 B. Its self_symbols line is replaced (OWNERS.tsv), RENAMED.tsv records the old spelling, and its standalone test's
  local struct is renamed EmitterModel so no source outside the kit keeps the old symbol. No other landed source names it.

## Landing
- Queue subject: `land: MC2_EM_1, the generic particle emitter's per-frame update gets its body, 2 rows (missing-code kit MC2_EM_1)`
- Body: `Adds NParticleEngine::CPSCEmitterGeneric::Update 0x00B11C70 (FableWin + Ego_r): start delay, initial burst and rate-based particle generation, RELOCATION_MATCH with a passing test. Respells the landed CalcIsFinishedGeneratingParticles 0x00B10220 to its PDB spelling (private, namespaced) so the new caller binds it; bytes unchanged.`
