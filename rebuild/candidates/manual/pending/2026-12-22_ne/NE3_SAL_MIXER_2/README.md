# NE3_SAL_MIXER_2: the discrete mixing functions of the GameCODA mixer take their SDK names

13 rows, 2 tracker moves: 2 split_unknown -> agree_descriptive (11 descriptive lines, 0 placement lines).

**Problem.** The functions that mix one source frame to the output planes were landed under the invented classes CMixBuffer and CSampleSink, and their two callers declared the same classes locally.

**Names.** Research of this lane, checked for each row against the SDK library and the callers.
- Source: the GameCODA SDK 2.10, `CODA/lib/Win32/CODAApi.lib`. The names are descriptive (one source), because no PDB name set covers this code.
- The mono, stereo and float quad forms are defined by the library. The quad and 5.1 forms with gains exist only in the older fork in the game; they are named in the library's style (MixFrameDiscreteQuad, MixFrameDiscrete5Point1, with the suffix Fade).


**Edit.** engine/CSalMixer.h gets one opt-in, FABLE_RETAIL_CSALMIXER_DISCRETE_FRAMES, off by default. The four landed rows that reach the header compile to the same object as at HEAD (hdrusers.py). The rows and both callers use the shared class; the row-local models go.

**Tests.** Unchanged; all pass against the new objects.

| address | verdict | name | evidence |
|---|---|---|---|
| 0x00C546E0 | caller | `?PumpBlock@CDecodedStream@@QAEXXZ` | its sink is the mixer: calls 0x00C58520 by name |
| 0x00C581D0 | descriptive | `?MixFrameMono@CSalMixer@@QAEXPBFQBG@Z` | GameCODA 2.10 SDK CODAApi.lib defines this symbol; called by the software voice's ring block 0x00C5C360 for a one-channel source |
| 0x00C58210 | descriptive | `?MixFrameMonoFade@CSalMixer@@QAEXPBFQBGQBF@Z` | GameCODA 2.10 SDK CODAApi.lib defines this symbol; called by the software voice's ring block 0x00C5C360 for a one-channel source |
| 0x00C58270 | descriptive | `?MixFrameDiscreteStereo@CSalMixer@@QAEXPBM@Z` | GameCODA 2.10 SDK CODAApi.lib defines this symbol; the float overload next to the landed MixFrameDiscreteQuad 0x00C58630 group |
| 0x00C582F0 | descriptive | `?MixFrameDiscreteStereo@CSalMixer@@QAEXPBH@Z` | GameCODA 2.10 SDK CODAApi.lib defines this symbol; the int overload |
| 0x00C58370 | descriptive | `?MixFrameDiscreteStereo@CSalMixer@@QAEXPBFQBG@Z` | GameCODA 2.10 SDK CODAApi.lib defines this symbol; called by the software voice's ring block 0x00C5C360 for a two-channel source |
| 0x00C58420 | descriptive | `?MixFrameDiscreteStereoFade@CSalMixer@@QAEXPBFQBGQBF@Z` | GameCODA 2.10 SDK CODAApi.lib defines this symbol; called by the software voice's ring block 0x00C5C360 for a two-channel source |
| 0x00C58520 | descriptive | `?MixFrameDiscreteQuad@CSalMixer@@QAEXPBM@Z` | GameCODA 2.10 SDK CODAApi.lib defines this symbol; called by the landed CDecodedStream::PumpBlock 0x00C546E0 with its four float blocks |
| 0x00C58740 | descriptive | `?MixFrameDiscreteQuad@CSalMixer@@QAEXPBFQBG@Z` | the SDK 2.10 CSalMixer has the mono, stereo and float quad forms; called by the software voice's ring block 0x00C5C360 for a four-channel source |
| 0x00C58880 | descriptive | `?MixFrameDiscreteQuadFade@CSalMixer@@QAEXPBFQBGQBF@Z` | the SDK 2.10 CSalMixer has the mono, stereo and float quad forms; called by the software voice's ring block 0x00C5C360 for a four-channel source |
| 0x00C58AB0 | descriptive | `?MixFrameDiscrete5Point1@CSalMixer@@QAEXPBFQBG@Z` | the SDK 2.10 CSalMixer has the mono, stereo and float quad forms; called by the software voice's ring block 0x00C5C360 for a six-channel source |
| 0x00C58CE0 | descriptive | `?MixFrameDiscrete5Point1Fade@CSalMixer@@QAEXPBFQBGQBF@Z` | the SDK 2.10 CSalMixer has the mono, stereo and float quad forms; called by the software voice's ring block 0x00C5C360 for a six-channel source |
| 0x00C5C360 | caller | `?MixRingBlock@CSoftwareStreamVoice@@QAEXXZ` | calls the mono, stereo, quad and 5.1 mixing functions by name |

**Copies.** Every draft object was checked for pick-any copies that differ from their retail home, with the corrected check (pk.sh from 2026-12-22 02:40 UTC on, which names the row's own function): 13 rows, none new.

**Callers left behind.** lostcall.py (census of HEAD plus bindnow.py on the present texts) looked for callers outside the kit that still use a name a row of the kit drops: none.

## Landing
- Queue subject: `land: the discrete mixing functions of the GameCODA mixer take their SDK names, 2 tracker moves (kit NE3_SAL_MIXER_2)`
- Body: `the mono, stereo, quad and 5.1 mixing functions of CSalMixer, named from the GameCODA SDK 2.10.`
