TITLE='the software mixer and its outputs write whole class tables'
LEN={'012b8f64':1,'012b5868':1}
WHY='''The software mixer of the audio library has three mixer classes (plain, MMX, SSE2), a limiter, and an output class for each way to the sound card: DirectSound, OpenAL, the Windows multimedia functions, and an empty one. At HEAD many of the constructors, destructors and deleting destructors stood on small local classes, and the functions in the slots had made-up names or names of other classes (`C3DAnimationUtil`, `CLandscapeBackgroundPatch`, `CVtable_012b8ed4`). So the class tables of these classes had too few slots or stand-in functions in them. This kit puts all of them on the shared classes of engine/CSalMixer.h, CSalOutputMM.h, CSalOutputNull.h and the new CSalOutputOpenAL.h.'''
OUTTEXT=''
ITEMS=['''## What changes in the code

- **The mixers.** `CSalMixerLimiter` is `CSalMixer` with six limiters. The MMX class derives from it and has functions of its own in slots 0, 2, 3 and 9; the SSE2 class derives from that one and has its own in slots 0, 3, 5, 8 and 9. Slot 2 of the SSE2 table is the MMX function 0x00C5C050, as in Fable.exe.
- **`CSalPlatform::CreateSw`** 0x00C3F9D0 expands the constructors of the MMX and the SSE2 mixer in place, at 0x00C3FA44 and 0x00C3FA70. No other function stores their tables. The object of its file writes the two constructors, the destructors and the deleting destructors by itself; no helper was needed. Six rows are thin rows of it.
- **The OpenAL outputs.** 0x00C3EE10, called at 0x00C3FB45 for output device 5, builds `CSalOutputOpenAL` or `CSalOutputOpenALReverb`. At HEAD it was called `CreateSwBufferedDirectSound`; it builds no DirectSound output. The enumerator of device 5 in the platform header keeps its landed name `C_OUTPUTDEV_BUFFERED_DS`.
- **0x00C57460 and 0x00C5D490** also had an edit by an editor of account A (ED1), which has landed. 0x00C5D490 keeps it: the call goes to `AccumulateFloatBlockSSE2`. In 0x00C57460 HEAD casts the global to `CSalOpenAL`; the kit uses the object `g_OpenAL` of engine/CSalOpenAL.h itself, so no cast is left.
- **Members of one global.** In 0x00C3F9D0, 0x00C57460, 0x00C579C0, 0x00C57AF0, 0x00C57B60, 0x00C57C90 and 0x00C57D80 a data reference is the global plus an offset. The addresses are those of Fable.exe.''',
'''## Host-model tests

Most tests of these rows are models that compile on the host and do not link the row, as at HEAD. The kit changes no test in this way: a test that linked its row still links it.''']
NAMETEXT='''The names have three sources; each function has its line in rebuild/oracles/descriptive_names.tsv.

1. **GameCODA SDK 2.10** (one source, `one-source:gamecoda-sdk`): the file CODAApi.lib has the symbol. The object file in the library is given in the line: SalPlatform.obj, SalMixer.obj, SalLimiter.obj, SalMixerMMX.obj, SalMixerSSE2.obj, SalOutputMM.obj, SalOutputNull.obj. Only file, object and symbol are named; no text and no bytes of the SDK are in the kit. No PDB has these classes.
2. **SDK class, argument list from Fable.exe**: four functions (0x00C57F60, 0x00C57FC0, 0x00C58040, 0x00C591C0). The library has the function name in this class; the argument list was read from the instructions here.
3. **OpenAL output** (`style`): `CSalOutputOpenAL`, `CSalOutputOpenALReverb` and `CSalPlatform::CreateSwOpenAL`. Neither the SDK nor a PDB has an OpenAL output: the library has outputs for DirectSound, kernel streaming, the multimedia functions and an empty one, and Fable.exe was built with a later state of it. The names rest on the functions themselves: they load OpenAL and call it, their tables have the ten slots of `CSalOutput` in the same order, and `CreateSw` builds them where it builds the other outputs. The style is that of `CSalOutputDs` and `CSalOutputDsReverb`.

`~CSalMixerLimiterSSE2` 0x00C3F7F0 is no symbol of the library. The class is there, the compiler writes its destructor, and only 0x00C3F7D0 calls it.'''
HDRTEXT='''New: engine/CSalOutputOpenAL.h. Changed, by switches that are off by default: engine/CSalOutputMM.h (FABLE_RETAIL_CSALOUTPUTMM_WAVECALLBACK, FABLE_RETAIL_CSALOUTPUTMM_WAVEHDR), engine/CSalMixer.h (FABLE_RETAIL_CSALMIXERLIMITER_IMPLICIT_CTOR) and engine/CSalPlatform.h (FABLE_RETAIL_CSALPLATFORM_CREATE_SW_OPENAL).'''
FLAGTEXT='''Each row takes the whole flag set of the file it is a thin row of: 0x00C3F090 /O2 /Oy /W3 /EHsc (as 0x00C3EFA0), and 0x00C3F660, 0x00C3F680, 0x00C3F690, 0x00C3F7B0, 0x00C3F7D0, 0x00C3F7F0 /O2 /Oy /W3 /EHsc /GS (as 0x00C3F9D0).

- The three deleting destructors stand in slot 0 of the table that the file stores: 0x00C3F090 in 0x012B5BE0, 0x00C3F690 in 0x012B5D40, 0x00C3F7D0 in 0x012B5DE0. The two destructors 0x00C3F680 and 0x00C3F7F0 are called only by them.
- The two constructors 0x00C3F660 and 0x00C3F7B0 are expanded in 0x00C3F9D0 (see above).'''
CALLERS='''@@OPENC@@'''
# selection of the four implicit members: see SELTEXT; answer of A pending
SELTEXT='''Six homes, 0x00C3F660, 0x00C3F680, 0x00C3F7B0, 0x00C3F7F0, 0x00C3EFA0 and 0x00C3F030, go from strong to pick-any (HOME_CHANGE.tsv). They are the constructors and destructors of CSalMixerLimiter, CSalMixerLimiterMMX and CSalMixerLimiterSSE2, and the kit leaves them to the compiler. The owner's answer for these six, and for no other function: "If the retail game left those sound functions to the compiler, we can do it that way" (2026-12-25, account C's chat). The proof for each:

| function | what it is | proof |
|---|---|---|
| 0x00C3F680 | destructor of CSalMixerLimiterMMX | Fable.exe has a bare jump of five bytes to 0x00C3F030. A destructor that is written out, even an empty one, stores its own class table first (11 bytes; A compiled a class of the same shape both ways); only an undeclared one gives the jump. Type record in CODAApiDbg.lib: 0x107. |
| 0x00C3F7F0 | destructor of CSalMixerLimiterSSE2 | the same: a bare jump of five bytes to 0x00C3F030; type record 0x107. |
| 0x00C3F030 | destructor of CSalMixerLimiter | it destroys the six limiters and the mixer base and stores no class table of its own, as an undeclared destructor does; type record 0x107. |
| 0x00C3EFA0 | constructor of CSalMixerLimiter | the bytes are the same in both forms; type record 0x103. CSalPlatform::CreateSw 0x00C3F9D0, whose file creates the mixers, writes the same 95 bytes from the undeclared constructor. |
| 0x00C3F660 | constructor of CSalMixerLimiterMMX | the bytes are the same in both forms; type record 0x103. |
| 0x00C3F7B0 | constructor of CSalMixerLimiterSSE2 | the bytes are the same in both forms; type record 0x103. |

The type records are those of the GameCODA SDK 2.10, library CODAApiDbg.lib. Each function of a class has an attribute there; the bit 0x100 means "written by the compiler". The three limiter classes have it (constructors 0x103, destructors 0x107). CSalMixer in the same file does not (0x3 and 0x7), because its source file writes both functions out, and 0x00C591F0 and 0x00C57EF0 stay strong here too. The attributes were read by the coordinator of account C. A second, weaker sign is the COMDAT selection in SalPlatform.obj: pick any for the limiter classes, no duplicates for CSalMixer. The deleting destructors 0x00C3F090, 0x00C3F690, 0x00C3F7D0, 0x00C57440, 0x00C57D60, 0x00C5DA40 and 0x00C5EF40 are pick-any as well, as every deleting destructor is.'''
OPEN='''The kernels `ScaleAccumulate16MMX_00c5be20` and `Row00c5d150::ScaleAccumulate16` keep their landed names with an address. 0x00C5ED80, slot 9 of the kernel-streaming output, keeps its stand-in name. The enumerator `C_OUTPUTDEV_BUFFERED_DS` stands for the OpenAL device. Five inline functions of `CSalOpenAL` stand strong in the row of their own address and pick-any in a row of this kit, as at HEAD and unchanged: 0x00C4D910 BufferData in 0x00C57B60, 0x00C57500 DeleteSources in 0x00C579C0, 0x00C4D870 GenBuffers in 0x00C57800, 0x00C57690 SourceQueueBuffers in 0x00C57B60, 0x00C576E0 SourceUnqueueBuffers in 0x00C57C90. The five homes are no rows of this kit; they become inline functions of the shared header in a later one.'''
SUBJECT='the software mixer and its outputs write whole class tables'
BODY='The mixer classes, the limiter and the OpenAL, multimedia and empty outputs of the audio library stand on shared classes, so VC7.1 writes all slots of their class tables. The names come from the GameCODA SDK 2.10 where it has them; those of the OpenAL output are descriptive. Seven rows get the flags of the file they stand in.'
