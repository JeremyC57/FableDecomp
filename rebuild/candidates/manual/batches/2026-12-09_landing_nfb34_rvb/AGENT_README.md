# run rvb (agent NFB34, 2026-12-09): the two EAX reverb-mute rows off the stand-in platform binder (0x00C71820, 0x00C71CF0)

**Needs at landing:** TABLE_CHANGES (1 delete), EXPECTED_MOVES (1 line, end state None). No header, no self change, no relabel, no
descriptive line, no catalog change (0x00C71CF0 keeps /EHsc), no T3 pull. The funclet row 0x01216730 includes 0x00C71CF0's source and
is not in the run: regraded in the after sandbox (evidence/FUNCLET_01216730_REGRADE.txt), PASS.
**Base:** wt_BEH69 = main 1ba66c6999, no stack. Main moved by two def76 landings while this was built (evidence/BASE_CHECK.txt).

| row | self (unchanged) | change |
|---|---|---|
| 0x00C71820 | `?DisableReverb@CAudioContextEAX@@UAEXXZ` | body is `g_OpenAL.EAX3SetGlobal(5, &room, 4)` (SDK header inline chain, expanded) |
| 0x00C71CF0 | `??1CAudioContextEAX@@QAE@XZ` | the same call; the stand-in global `g_pfnEAXSet_0143bea0` is gone (it is m_pEAXSet, +0xF0 of the platform object) |

Both rows drop the row-local `struct CAudioContext` / `g_AudioContext` and reach the platform object through engine/CSalOpenAL.h (B's
header, via engine/CSalOpenALVoice.h) on the macro path of the landed EAX rows. 0x00C71CF0 was not in the brief's list: the compiled
census found it binding the same stand-in, and it is the destructor of the same class as 0x00C71820.

## Not clean / inferred
- The rows keep the stand-in class CAudioContextEAX (vftable 0x012BEDF4; NFB32 reads it as the reverb class, {0x00C55F00, 0x00C71710,
  0x00C71CF0, 0x00C71CD0, 0x00C71820}) and 0x00C71CF0's row-local base / marker structs: the reverb class cut is not done.
- That EAX3SetGlobal is what retail's source called is inferred from the bytes only (the three inlines expand to the landed instruction
  sequence; the SDK reverb class was not compared for these two rows).
- The funclet regrade compiled the new parent: checked on the kept object (it defines ?EAX3SetGlobal@CSalOpenAL; evidence/FUNCLET_01216730_REGRADE.txt).
- relsym's one problem (undefined ?v00@CAudioContextBase_00c71cf0) is at HEAD too.
- D-NFB32-1 stays open (stand-in table line for 0x00C4D740, witness 0x00C55980). Tests unchanged.
## Gates
evidence/GATES.txt.
