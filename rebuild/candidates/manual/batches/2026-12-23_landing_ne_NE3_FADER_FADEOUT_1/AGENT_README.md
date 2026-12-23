# NE3_FADER_FADEOUT_1: the reverb fader's fade-out has its name, 3 rows

Built at 784df6d875 with `respell_batch.py prep / build --headers` (hand row edits: `logs/edits.patch`).

**Problem.** 0x00C25EA0 stood as `CView_00c11860::Update` on local classes, although it is the twin of `CFader::FadeIn` 0x00C25E00 and the manifest calls it CFader::FadeOut. Its only caller 0x00C11860 (CSoundEventManager::SetReverbParameters) used local views of the manager, the fader and the parameters.

**Change.** 0x00C25EA0 is `?FadeOut@CFader@@QAEXXZ` on libpk/CFader.h (two new opt-ins: the declaration, and a GetValue with the angle wrap written in it); 0x00C11860 stands on libpk/CSoundEventManager.h and uses its members. The unwind funclet 0x012115BA includes that row; only its head comment changes. No other row's text changes.

**Why a second spelling of GetValue.** The header's older opt-in calls WrapAngle, and the object would then carry a pick-any copy of it against the strong row 0x00C0B4C0: a duplicate definition in a link. The new spelling compiles to the same bytes, equal to retail's out-of-line copy 0x00C0B730, and leaves no such copy. (0x00C3A7D0 uses the older opt-in and has that copy at HEAD; not touched here.)

**Name.** Descriptive (libpk has no PDB or RTTI): state 0 is the one in which CFader::Update 0x00C25F40 lowers the level. This is the libpk fader, not the script class CFader of the PDBs.

**Tests.** The three tests ran copies of the code; they now run the rows' own code. 21 wrong bodies were compiled, all fail (logs/mutants.log).

**Tracker.** One move: 0x00C25EA0 from standin to agree_descriptive.

## Landing
- Queue subject: `land: the reverb fader's fade-out has its name, and its caller stands on the shared header (NE3_FADER_FADEOUT_1)`
- Body: `0x00C25EA0 is CFader::FadeOut, the twin of FadeIn; SetReverbParameters 0x00C11860 uses the shared classes instead of local views.`
