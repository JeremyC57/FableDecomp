# Kit GEN_TICK_1: the timer function of the audio resources gets its class, which closes an open name of the link

**Fix.** The class table of CAudioResources, 0x012B3290, has one slot, and the landed rows 0x00C1C230 and 0x00C1C700 emit it with the name `?Tick@CAudioResources@@UAEXXZ`. Nothing defined that name: the function of the slot, 0x00C1C110, stood under `CAIStateGroup_JackOfBladesBase_00c1c110::Shutdown`. It is CAudioResources::Tick now, on the shared headers.
- 0x00C1C110 calls 0x00C11F50, the landed CSoundEventManager::UpdatePlaybacks, and 0x00C092D0, and it refers to them by their own names now.
- 0x00C092D0 was `CPixelShader_00c092d0::Close`. It gets the owner of the event manager, a CSoundSystem, and calls the landed CSoundSystem::Update 0x00C091F0. It is CSoundSystem::TimerUpdate.
- 0x00C15C70 was `CTCInventoryMagic_00c15c70::Update`. It gets the player of the sound system. It is CSoundPlayer::Update.
- 0x01212460, 0x01210B6C and 0x01211C18 are the unwind rows of the three.

**Names.** libpk has no PDB and no RTTI, so all three names are descriptive (basis style, DESCRIPTIVE.tsv). `Tick` is not new: it comes from the landed header libpk/CAudioResources.h, which declares the slot so because the 50 Hz timer of CSoundEventManager has the audio resources as its target.

**Header edits.** libpk/CSoundSystemOwner.h gets the switch FABLE_RETAIL_CSOUNDSYSTEM_TIMERUPDATE (default off): the two functions, the instance manager of CSoundPlayer at +0x08, and the members +0x70 to +0x78 of CSoundSystem with the types that 0x00C092D0 reads. libpk/CSoundEventManager.h declares UpdatePlaybacks in the layout that these rows use, under its existing switch.

**Tests.** All 6 pass.

**Debt.** None.

## Landing
- Queue subject: `land: 6 rows, the timer function of the audio resources gets its class, one open name of the link closes`
- Body: `Link-first (kit GEN_TICK_1): 0x00C1C110 is CAudioResources::Tick, the only slot of the class table 0x012B3290; its callees 0x00C092D0 and 0x00C15C70 are CSoundSystem::TimerUpdate and CSoundPlayer::Update. Descriptive names, libpk has no PDB.`
