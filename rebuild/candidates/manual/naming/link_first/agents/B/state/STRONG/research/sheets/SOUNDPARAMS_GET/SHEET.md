# SOUNDPARAMS_GET: CSoundPlayParameters getters, SetMinDist, SetMaxDist

## Names
- 00c1b9c0 ?GetGain@CSoundPlayParameters@@QBEMXZ. Descriptive (libpk has no PDB): the landed 00c20580 and engine header declare it; the matching setter has the LHA::CResourceOptions field name.
- 00c1b9e0 ?GetPitch@CSoundPlayParameters@@QBEMXZ. Descriptive (libpk has no PDB): the landed 00c20580 and engine header declare it; the matching setter has the LHA::CResourceOptions field name.
- 00c1ba00 ?GetPitchVar@CSoundPlayParameters@@QBEMXZ. Descriptive (libpk has no PDB): the landed 00c20580 and engine header declare it; the matching setter has the LHA::CResourceOptions field name.
- 00c1ba60 ?GetMinDist@CSoundPlayParameters@@QBEMXZ. Descriptive (libpk has no PDB): the landed 00c20580 and engine header declare it; the matching setter has the LHA::CResourceOptions field name.
- 00c1ba70 ?GetMaxDist@CSoundPlayParameters@@QBEMXZ. Descriptive (libpk has no PDB): the landed 00c20580 and engine header declare it; the matching setter has the LHA::CResourceOptions field name.
- 00c1ba80 ?GetPriority@CSoundPlayParameters@@QBEIXZ. Descriptive (libpk has no PDB): the landed 00c20580 and engine header declare it; the matching setter has the LHA::CResourceOptions field name.
- 00c1ba90 ?GetLoopCount@CSoundPlayParameters@@QBEHXZ. Descriptive (libpk has no PDB): the landed 00c20580 and engine header declare it; the matching setter has the LHA::CResourceOptions field name.
- 00c1bac0 ?GetGroup@CSoundPlayParameters@@QBEIXZ. Descriptive (libpk has no PDB): the landed 00c20580 and engine header declare it; the matching setter has the LHA::CResourceOptions field name.
- 00c1bad0 ?GetInterruptable@CSoundPlayParameters@@QBE_NXZ. Descriptive (libpk has no PDB): the landed 00c20580 and engine header declare it; the matching setter has the LHA::CResourceOptions field name.
- 00c1bb00 ?GetProbability@CSoundPlayParameters@@QBEMXZ. Descriptive (libpk has no PDB): the landed 00c20580 and engine header declare it; the matching setter has the LHA::CResourceOptions field name.
- 00c1bb80 ?SetMinDist@CSoundPlayParameters@@QAEXM@Z. Descriptive (libpk has no PDB): the landed 00c20580 and engine header declare it; the matching setter has the LHA::CResourceOptions field name.
- 00c1bba0 ?SetMaxDist@CSoundPlayParameters@@QAEXM@Z. Descriptive (libpk has no PDB): the landed 00c20580 and engine header declare it; the matching setter has the LHA::CResourceOptions field name.

## Rows to edit (20; symbols and opt-ins: rows.tsv)
- 00c1b9c0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/SOUNDPARAMS_GET/src/00c1b9c0.cpp): body `return (float)GainCode * (1.0f / 127.0f);` on the shared header; new self.
- 00c1b9e0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/SOUNDPARAMS_GET/src/00c1b9e0.cpp): body `return (float)PitchCode * 0.01f;` on the shared header; new self.
- 00c1ba00 (draft, NOT compiled: /opt/fable_lane/sr/sheets/SOUNDPARAMS_GET/src/00c1ba00.cpp): body `return (float)PitchVarCode * 0.01f;` on the shared header; new self.
- 00c1ba60 (draft, NOT compiled: /opt/fable_lane/sr/sheets/SOUNDPARAMS_GET/src/00c1ba60.cpp): body `return DecodeFixed16(MinDistCode);` on the shared header; new self.
- 00c1ba70 (draft, NOT compiled: /opt/fable_lane/sr/sheets/SOUNDPARAMS_GET/src/00c1ba70.cpp): body `return DecodeFixed16(MaxDistCode);` on the shared header; new self.
- 00c1ba80 (draft, NOT compiled: /opt/fable_lane/sr/sheets/SOUNDPARAMS_GET/src/00c1ba80.cpp): body `return PriorityCode;` on the shared header; new self.
- 00c1ba90 (draft, NOT compiled: /opt/fable_lane/sr/sheets/SOUNDPARAMS_GET/src/00c1ba90.cpp): body `return LoopCountCode;` on the shared header; new self.
- 00c1bac0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/SOUNDPARAMS_GET/src/00c1bac0.cpp): body `return GroupCode;` on the shared header; new self.
- 00c1bad0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/SOUNDPARAMS_GET/src/00c1bad0.cpp): body `return PlaybackFlags & 1;` on the shared header; new self.
- 00c1bb00 (draft, NOT compiled: /opt/fable_lane/sr/sheets/SOUNDPARAMS_GET/src/00c1bb00.cpp): body `return (float)ProbabilityCode * (1.0f / 65535.0f);` on the shared header; new self.
- 00c1bb80 (draft, NOT compiled: /opt/fable_lane/sr/sheets/SOUNDPARAMS_GET/src/00c1bb80.cpp): body on the shared header, as the landed SetPitch 00c1bb40; new self.
- 00c1bba0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/SOUNDPARAMS_GET/src/00c1bba0.cpp): body on the shared header, as the landed SetPitch 00c1bb40; new self.
- 00c12940 (draft, NOT compiled: /opt/fable_lane/sr/sheets/SOUNDPARAMS_GET/src/00c12940.cpp): replace the local CSoundPlayParameters / CSoundPlayParameterOverride (lines 34 to 60) by libpk/CSoundPlayParameterOverride.h and call the getters by their field names. Holds a B claim (B_STRONG_31): take that kit's text as the base.
- 00c61ca0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/SOUNDPARAMS_GET/src/00c61ca0.cpp): the member at +8 of the sound is the play-parameter record: include the header, call GetProbability(). Also new self ?Reschedule@CAmbientEvent@@QAEXPAVCAmbientEmitter@@@Z: rename CInitialiser to CAmbientEvent, SParticle to CAmbientEmitter (both rows define ?ResolveMovementBandType@CInitialiser@@... today, a double strong name).
- 00c62400 (draft, NOT compiled: /opt/fable_lane/sr/sheets/SOUNDPARAMS_GET/src/00c62400.cpp): the member at +8 of the sound is the play-parameter record: include the header, call GetProbability(). Also new self ?Schedule@CAmbientTrigger@@QAEXPAVCAmbientSource@@@Z: rename CInitialiser to CAmbientTrigger, SParticle to CAmbientSource (both rows define ?ResolveMovementBandType@CInitialiser@@... today, a double strong name).
- 00c1e780 (draft, NOT compiled: /opt/fable_lane/sr/sheets/SOUNDPARAMS_GET/src/00c1e780.cpp): the entry's member at +8 is the play-parameter record: header include, `GetLoopCount() == -1` (endless loop).
- 00c1e7d0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/SOUNDPARAMS_GET/src/00c1e7d0.cpp): the entry's member at +8 is the play-parameter record: header include, `GetLoopCount() == -1` (endless loop).
- 00c119d0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/SOUNDPARAMS_GET/src/00c119d0.cpp): header include in place of the one-line local struct; GetCategory -> GetGroup.
- 00c199a0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/SOUNDPARAMS_GET/src/00c199a0.cpp): header include; GetDamage -> GetMaxDist (the row returns the largest maximum distance of a sound group; its own invented self stays, no caller binds it).
- 00c62530 (draft, NOT compiled: /opt/fable_lane/sr/sheets/SOUNDPARAMS_GET/src/00c62530.cpp): drop the local range class; the include of CSoundPlayParameterOverride.h moves above the sound struct and gets two more opt-ins.

## Settled: do not decide again
- All homes are strong rows with one definition each; no definer moves.
- Unit SOUNDPARAMS (SR12, group HOLD in WAVE2_FINAL): owner 00c1bc90 becomes CSoundPlayParameters::Initialise with all 12 setters and EncodeFixed16 as visible bodies (declarations only did not match). It then needs thin rows for 00c1bb20 00c1bb40 00c1bb60 00c1bc70 (A holds these four), 00c1bbc0 00c1bbd0 00c1bbe0 00c1bbf0 00c1bc00 00c1bc10, 00c1ba20, and for 00c1bb80 00c1bba0 of this sheet. This sheet does not need the unit and may land first.
- Eight of the homes (00c1b9c0 00c1ba00 00c1ba60 00c1ba70 00c1ba80 00c1ba90 00c1bac0 00c1bad0) were not in my list. The same header settles them and the same callers bind them, so they are here; they need claims.

## Read or inferred
- Read: every source named here, disassembly of the getters, the header.
- Inferred: that 00c12940 keeps its bytes with the header struct (align 2 instead of 4, same size 20); `PlaybackFlags & 1` as bool (landed GetStreamed has the same xor/mov/and shape).

STATUS: READY TO TRY (compile 00c12940, 00c1bad0, 00c62530 first; the others are one-line bodies)
