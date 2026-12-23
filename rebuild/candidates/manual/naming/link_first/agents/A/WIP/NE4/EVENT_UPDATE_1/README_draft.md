# NE3_EVENT_UPDATE_1: the reverb step of the sound-event manager under one set of names, 19 rows

Built with `respell_batch.py prep / build --headers` (hand row edits: `logs/edits.patch`; NUMBER_SYMBOL.tsv). Moves: 15, each to an agreeing state (EXPECTED_MOVES.tsv); 0x01211860 is the handler row of 0x00C13700's name and follows it.

**Problem.** The functions behind `CSoundEventManager::Update` 0x00C12880 stood under labels of other classes (a brothel script, a hero-push component, a bank file), and callers used names no row defines. A plain link stops there: CObservable::AddObserver (three spellings), CRequestTimer, CRequestHandler, CEntry, CV_BordelloScript::UpdateChildren, CSoundEventManager::Rebuild. 0x00C1C220 passed the address 0x012B3238 as a number.

**Names.** No PDB has these classes. The type records of Ego_r, FableWin and Ego_d were read: LHA::CEngine is a pure interface of 37 slots without an update step, and no LHA class fits the resources object. So the names are descriptive (DESCRIPTIVE.tsv has the ground for each); CFader is libpk's fader, not the script class CFader of the PDBs.
- 0x00C12040 CSoundEventManager::UpdateReverb, 0x00C12000 CSoundEventManager::UpdatePlaybackReverbLevels, 0x00C27540 CCodaPlayback::UpdateReverbLevel (was a generated name)
- 0x00C1C210 CAudioResources::SetReverbParameters (empty in the release build), 0x00C1C220 CAudioResources::Init (the name its landed caller uses)
- 0x00C25DE0 CFader::IsTailOver, 0x00C25E00 CFader::FadeIn, 0x00C25E80 CFader::SetTailWaitTime (was SetMaxRate: LHA's SetReverbTailWaitTimeMS passes the value, and IsTailOver compares it with the silent time)
- `FreeBuffer(CBankFileAsyncData*)` leaves 0x00C25E00; it already stands at its own address, 0x009D5410.

**Rows.** Thirteen rows on the shared libpk headers, and the four exception-handler rows of 0x00C11710, 0x00C11780, 0x00C117F0 and 0x00C12880, whose code does not change. The two other fader setters, 0x00C25E20 and 0x00C25E50, join them (see Fader). The kit lists 106 rows: the other 87 only reach a changed header, were compiled both ways and are equal. The builder adds a `// Flags:` comment line to 18 handler files; nothing else changes in them. 0x00C12880 keeps its local model of the event pool; only the callee name changes there.
- 0x00C1C220: the 84 bytes at 0x012B3238 are a file-static `LHA::CReverbParameters`, equal to the exe (NUMBER_SYMBOL.tsv).
- 0x00C27540 jumps to 0x00C271E0, whose class is still called CPhysicalPlayer. That is the same class as CCodaPlayback (table 0x012B4034); a later kit merges the names.

**Fader.** 0x00C25E20, 0x00C25E50 and 0x00C25E80 become Option S thin rows of the constructor 0x00C26010, whose object defines all four functions strongly. This is not a rule 3 home change: nothing becomes pick-any.
- At HEAD the constructor's object and the three rows each define the setters strongly, a duplicate for the linker.
- Compile test for the one file: the constructor calls the three setters without loading ecx again, 72 bytes as in retail. With the bodies as pick-any copies from the header (`inline` under `auto_inline(off)`, and `__declspec(noinline)`), VC7.1 reloads ecx before two calls and the code no longer matches. It leaves the reload out only when the bodies stand strongly in the same file.

**Headers.** Opt-ins only, but for one member: CFader's `m_maxRate` is now `m_tailWaitTime`. Changed: CFader.h, CAudioResources.h, CSoundEventManager.h, CCodaPlayback.h, and CSoundEventGroup.h (one declaration under a new macro that only 0x00C27540 defines).
- 0x00C1C230 and 0x00C1C700 (GEN6) compile unchanged with the new CAudioResources.h: whole objects equal, debug records aside.
- All users: 454 files (landed sources and tests that reach one of the first four headers) were compiled with HEAD's headers and with the new ones, and the whole objects compared, debug records aside. 450 are equal.
  The 4 that differ are the exception-handler rows of this kit, 0x01211584, 0x01211596, 0x012115A8 and 0x0121175D, and only in the callee name the kit corrects.
  The two trees stood at paths of equal length, because an object stores its path (`__FILE__` in 21 tests) and `.sxdata` moves with the path's length (44 files). No file was resolved by hand.

**Tests.** All 15 rows with own code include their row's source; 18 deliberately wrong sources fail.

**Seen, not changed.** 0x00C25EA0 (starts the fade out) still has the symbol CView_00c11860::Update; it links, and goes into a later kit with its caller 0x00C11860.

## Landing
- Queue subject: `land: the reverb step of the sound-event manager and libpk's fader take one set of names, 19 rows (NE3_EVENT_UPDATE_1)`
- Body: `Link-first (NE4, kit NE3_EVENT_UPDATE_1): the callees of CSoundEventManager::Update 0x00C12880 stood under labels of other classes, so their callers asked for names no row defines. 13 rows on the shared libpk headers, two more fader setters and four exception-handler rows; the three setters are taken from the constructor's file, so each is defined once; 0x00C1C220 passes the default reverb block by name (NUMBER_SYMBOL.tsv). Names descriptive (libpk: no PDB). Built at 884ad22ae2.`
