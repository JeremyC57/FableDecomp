# PARTICLE_CREATE: CTCDParticleEmitter::Create 006E11F0 on the shared headers; settles the constructor 006E2640
Nothing was compiled for this sheet. "Read" = seen in retail bytes, a source or a table; "inferred" is marked.
## Names
- 006e2640 public: __thiscall CTCDParticleEmitter::CParticleCreationParameters::CParticleCreationParameters(long, long, float, class CRightHandedSet const &). Self right (landed on engine/CTCDParticleEmitter.h; FableWin). Its only caller is 006e11f0.
## Rows to edit (1; symbols, drafts and opt-ins: rows.tsv)
- 006e11f0: replace the namespace X_006e11f0 model by the shared headers: text after the two landed siblings 006e0880 (Create from one id) and 006e13e0 (OnCreate, same parameter block); draft in src/
## Header edits
- none expected; CThing::PhysicsTC (+0x60) may need its accessor
## Settled, do not decide again
- Name: Ego_r and FableWin, nine landed callers bind it. Its row still has an invented self.
- Same edit gives five more callees their landed names: 004C9B80 CThing::Kill, 006E2710 CCountedPointer<CParticleCreationParameters>::Reset, 0099EAE0, 0099EBF0, 013B8A1C.
- 0125FEDC is the constant 0.9f of landed 006e13e0 (inferred from the same expression there).
## Read or inferred, other groups
- Inferred: the order `ParticleTypeID = 0`, then the two flag bits (retail stores +0x10 and +0x44 around `mov ecx, edi`).
- Fallback: keep the row's model and only take CParticleCreationParameters, Reset and the self from the shared headers.

STATUS: READY TO TRY (compile 1 row; more than one round is likely)
