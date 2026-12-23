# NE3_EVENT_UPDATE_1: the reverb step of the sound-event manager under one set of names, 17 rows

Built with `respell_batch.py prep / build --headers` (hand row edits: `logs/edits.patch`; NUMBER_SYMBOL.tsv). Needs number_symbol.patch in the tree.

**Problem.** The functions behind `CSoundEventManager::Update` 0x00C12880 stood under labels of other classes (a brothel script, a hero-push component, a bank file), and callers used names no row defines. A plain link stops there: CObservable::AddObserver (three spellings), CRequestTimer, CRequestHandler, CEntry, CV_BordelloScript::UpdateChildren, CSoundEventManager::Rebuild. 0x00C1C220 passed the address 0x012B3238 as a number.

**Names.** No PDB has these classes. The type records of Ego_r, FableWin and Ego_d were read: LHA::CEngine is a pure interface of 37 slots without an update step, and no LHA class fits the resources object. So the names are descriptive (DESCRIPTIVE.tsv has the ground for each); CFader is libpk's fader, not the script class CFader of the PDBs.
- 0x00C12040 CSoundEventManager::UpdateReverb, 0x00C12000 CSoundEventManager::UpdatePlaybackReverbLevels, 0x00C27540 CCodaPlayback::UpdateReverbLevel (was a generated name)
- 0x00C1C210 CAudioResources::SetReverbParameters (empty in the release build), 0x00C1C220 CAudioResources::Init (the name its landed caller uses)
- 0x00C25DE0 CFader::IsTailOver, 0x00C25E00 CFader::FadeIn, 0x00C25E80 CFader::SetTailWaitTime (was SetMaxRate: LHA's SetReverbTailWaitTimeMS passes the value, and IsTailOver compares it with the silent time)
- `FreeBuffer(CBankFileAsyncData*)` leaves 0x00C25E00; it already stands at its own address, 0x009D5410.

**Rows.** Thirteen rows on the shared libpk headers, and the four exception-handler rows of 0x00C11710, 0x00C11780, 0x00C117F0 and 0x00C12880, whose files do not change. 0x00C12880 keeps its local model of the event pool; only the callee name changes there.
- 0x00C1C220: the 84 bytes at 0x012B3238 are a file-static `LHA::CReverbParameters`, equal to the exe (NUMBER_SYMBOL.tsv).
- 0x00C27540 jumps to 0x00C271E0, whose class is still called CPhysicalPlayer. That is the same class as CCodaPlayback (table 0x012B4034); a later kit merges the names.

**Headers.** Opt-ins only, but for one member: CFader's `m_maxRate` is now `m_tailWaitTime`. Changed: CFader.h, CAudioResources.h, CSoundEventManager.h, CCodaPlayback.h.
- 0x00C1C230 and 0x00C1C700 (GEN6) compile unchanged: (RESULT).
- All users: (COUNT) files compiled with HEAD's and with the new headers; (RESULT). Flagged and resolved by hand, all for one reason: `.sxdata` holds the place of the exception handler in the symbol table, which moves with the length of the source path, and the HEAD copy stood at another path. The handler's name is the same on both sides: (LIST).

**Tests.** All 13 include their row's source; 14 deliberately wrong sources fail.

**Seen, not changed.** 0x00C25EA0 (starts the fade out) still has the symbol CView_00c11860::Update; it links, and goes into a later kit with its caller 0x00C11860.
