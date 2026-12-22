# GEN_SDK_5: the GameCODA OpenAL device class CSalOpenAL, its mixer member, and the definition of g_OpenAL

**What it closes.** `?g_OpenAL@@3VCSalOpenAL@@A` (0x0143BDB0) was defined by 0x01224BC0 as an object of a one-byte stand-in class, while its users reach 0x1B4 bytes into it
(LINK_STILL_OPEN.tsv, "the variable of the object is too small"). The row now defines `CSalOpenAL g_OpenAL;` with the whole class, 0x1B8 bytes; engine/CSalOpenAL.h asserts the size.

**Class rename.** Allowed by the owner's decision of 2026-12-22 (EXTRA_RULES, "rename all remaining invented classes to their real names"). Same bodies, same layout.

**Names.** One source, the GameCODA SDK 2.10 library `CODAApi.lib` (SalOpenAL.obj, SalSysMixerCtrl.obj); no PDB set has these classes, so every line in DESC.tsv is descriptive. Each retail body was
compared with the SDK's function of that name by size, callees and strings:

| row | was | now | SDK bytes / retail bytes |
|---|---|---|---|
| 0x00C55980 | CAudioContext::LoadEntryPoints | CheckDLL | 53 / 53 |
| 0x00C559C0 | CAudioContext::DestroyContext | DestroyContext | 63 / 71: retail first makes no context current |
| 0x00C55AA0 | CAudioContext::OpenDevice | OpenDevice | 82 / 82 |
| 0x00C55B00 | CAudioContext::CreateContext | CreateAndMakeContext | 107 / 107 |
| 0x00C55B70 | CAudioContext::Reset | ClearALFunctionPointers | 262 / 268: retail clears one entry point more |
| 0x00C55C80 | CScreenEffectOwner_00c55c80::Reset | ClearFunctionPointers | 59 / 80 |
| 0x00C55CD0 | CParticleTypePair_00c55cd0 | constructor | 91 / 147: retail has an EH frame |
| 0x00C55DA0 | CAudioContext::GetPreferredDeviceName | FindDefaultAudioDevice | 392 / 348: other signature, see below |
| 0x00C561F0 | CAudioContext::IsExtensionPresent | IsExtensionPresent | 86 / 86 |
| 0x00C56290 | CAudioContext::CloseDevice | CloseDevice | 82 / 82 |
| 0x00C562F0 | CAudioContext::SupportsEAX3 | IsCreativeHW | 126 / 126 |
| 0x00C565F0 | CAudioContext::Initialise | LoadDLL | 240 / 535: retail also tries the current directory |
| 0x00C568F0 | CAudioContext::InitialiseListener | InitializeParameters | 334 / 334 |
| 0x00C71420 | CUnprovenMixerVolumeControl_00c71420 | CSalSysMixerCtrl constructor | 16 / 16 |
| 0x00C716C0 | free function | CSalSysMixerCtrl destructor | 5 / 5 |
| 0x00C71430 | CAudioMixer::EnumerateAndOpenDevice | CSalSysMixerCtrl::Create | 364 / 402: retail has /GS |
| 0x00C715D0 | CAudioMixer::CloseAndCleanup | CSalSysMixerCtrl::Release | 105 / 105 |
| 0x00C71640 | CAudioMixer::SetVolume | CSalSysMixerCtrl::SetWaveOutVolume | 122 / 122 |
| 0x00C557F0, 0x00C55800, 0x00C55810, 0x00C55820 | stand-ins | CSalHw destructor, ProcessStart, ProcessEnd, deleting destructor | the slots of table 0x012B8B50 |

- **Two signatures are retail's, not the SDK's.** LoadDLL returns bool (the SDK's returns nothing); FindDefaultAudioDevice returns bool and fills the caller's buffer (the SDK's returns the name and takes a
  `bool*`). Both follow from the retail bodies and their callers. The DESC lines say so.
- **One name is a best guess.** 0x00C56420 is `?UnloadDLL@CSalOpenAL@@QAEXXZ` (basis `style`). It drops one reference and undoes LoadDLL at zero. The SDK has no such function; its `Release` is slot 2 of the
  class table, 0x00C56490, which calls this row.
- The access letters are the SDK's: CheckDLL, OpenDevice, CreateAndMakeContext, DestroyContext, CloseDevice, both Clear... functions, FindDefaultAudioDevice, IsCreativeHW and InitializeParameters are private.

**Headers.** `engine/CSalSysMixerCtrl.h` is new. `engine/CSalOpenAL.h` gets three add-only opt-ins: FABLE_RETAIL_CSALOPENAL_DEVICE_API (the whole object with the SDK's member names), FABLE_RETAIL_CSALOPENAL_LOAD_DLL
(LoadDLL, UnloadDLL, IsLoaded) and FABLE_RETAIL_CSALHW_ALL_SLOTS (slots 6 to 11 of CSalHw). The member names and offsets are those of the SDK's own type record (CODAApiDbg.lib, SalOpenAL.obj, 0x1AC bytes). Retail
has one entry point more (alGetEnumValue, +0xEC) and two members more at the end; the slots +0xE4 and +0xE8 follow retail's name strings. The two-member layout that FABLE_RETAIL_CSALOPENAL_DESTRUCTOR carried, with
its stand-in class CMixerHandle, is gone: its only users, 0x00C56370 and 0x0122AE30, are in this kit and use the whole object.

**Home changes (15), form "Option S thin home".** Seven rows of this class need the body of inline members, so their objects also carry a pick-any copy of each member. 15 of those members are rows of their own, whose
sources defined them out of line (a strong definition); the linker reports a strong and a pick-any definition as a duplicate. Each of the 15 rows now includes the unit that needs the body (THIN.tsv, OPTION_S.tsv), and every copy
is pick-any with the home's bytes and relocation names (tables below, `logs/kit_6b.log`):

| unit | homes that include it |
|---|---|
| 0x00C4D9B0 | 0x00C4D8C0 DeleteBuffers, 0x00C4D7D0 Resume, 0x00C4D790 Suspend |
| 0x00C55DA0 | 0x00C55A60 GetALCString, 0x00C55A10 IsALCExtensionPresent |
| 0x00C562F0 | 0x00C561A0 GetString |
| 0x00C568F0 | 0x00C56150 DistanceModel, 0x00C56590 EAX3SetGlobal, 0x00C558A0 EAXSet, 0x00C56250 EAXSetGlobal, 0x00C560F0 Listener3f |
| 0x00C56370 | 0x00C559C0 DestroyContext |
| 0x00C55CD0 | 0x00C55B70 ClearALFunctionPointers, 0x00C55C80 ClearFunctionPointers |
| 0x00C56A40 | 0x00C565F0 LoadDLL |

The first eleven (0x00C4D8C0 to 0x00C560F0) change nothing else: no name, no byte. The SDK library has the same picture: SalOpenAL.obj carries these members as COMDATs. The `*_OUTOFLINE` opt-ins that these rows used stay in the
header, without a user in this kit.

**Rows that follow without a new name.** 0x01224BC0 (definition), 0x0122AE30 (exit-time destruction), 0x00C56370, 0x00C56490, 0x00C56A40 and 0x00C4D9B0 lose their local models and casts. 0x00C56A40 expands LoadDLL as
at HEAD.

**The constructor's exception state.** Retail stores no EH state after the mixer member is built, although the member has a destructor. The two bodies in front of the constructor (0x00C55B70, 0x00C55C80, as in
retail's order) let the compiler see that what follows cannot throw; no `throw()` is needed. The bodies are `inline` there, so each object carries a pick-any copy equal to the row.

**Still under the old name.** 0x00C57460 and 0x00C3EC30 still say g_AudioContext; they are in GEN_SDK_3, after NE3_SAL_MIXER_1. So 0x0143BDB0 stays split until then, and so does 0x00C565F0, which 0x00C57460 calls
as CAudioContext::Initialize.

**Tests.** Unchanged: they use their own models.

**Undefined names.** Names that the kit's objects refer to and nothing defines: 40 at HEAD, 30 after the kit. New to the link: 0. (1 names are only new to these rows: a landed row already leaves them undefined.)

**Definer comparison (gate step 6b, both directions).** Run on the built objects with `strongdef_check.py` and `comdat_cmp.py`; log `logs/kit_6b.log`.
- New selves: 24. Landed units that define one of them: 0 copies.
- Functions of other landed rows that the kit's objects emit: 26:

| row | function | selection here | home | selection of the home | code identical | origin |
|---|---|---|---|---|---|---|
| 0x00C4D790 | `?GetError@CSalOpenAL@@QAEHXZ` | pick-any | 0x00C4D960 | pick-any | yes | new |
| 0x00C4D7D0 | `?GetError@CSalOpenAL@@QAEHXZ` | pick-any | 0x00C4D960 | pick-any | yes | new |
| 0x00C4D8C0 | `?GetError@CSalOpenAL@@QAEHXZ` | pick-any | 0x00C4D960 | pick-any | yes | new |
| 0x00C4D9B0 | `?GetError@CSalOpenAL@@QAEHXZ` | pick-any | 0x00C4D960 | pick-any | yes | new |
| 0x00C557F0 | `??1CCodaObjectBase@@UAE@XZ` | pick-any | 0x00C3C830 | pick-any | yes | new |
| 0x00C557F0 | `??_GCCodaObjectBase@@UAEPAXI@Z` | pick-any | 0x00C3C840 | pick-any | yes | new |
| 0x00C55820 | `??1CCodaObjectBase@@UAE@XZ` | pick-any | 0x00C3C830 | pick-any | yes | new |
| 0x00C55820 | `??_GCCodaObjectBase@@UAEPAXI@Z` | pick-any | 0x00C3C840 | pick-any | yes | new |
| 0x00C559C0 | `??1CCodaObjectBase@@UAE@XZ` | pick-any | 0x00C3C830 | pick-any | yes | new |
| 0x00C559C0 | `??_GCCodaObjectBase@@UAEPAXI@Z` | pick-any | 0x00C3C840 | pick-any | yes | new |
| 0x00C55B70 | `??1CCodaObjectBase@@UAE@XZ` | pick-any | 0x00C3C830 | pick-any | yes | new |
| 0x00C55B70 | `??_GCCodaObjectBase@@UAEPAXI@Z` | pick-any | 0x00C3C840 | pick-any | yes | new |
| 0x00C55C80 | `??1CCodaObjectBase@@UAE@XZ` | pick-any | 0x00C3C830 | pick-any | yes | new |
| 0x00C55C80 | `??_GCCodaObjectBase@@UAEPAXI@Z` | pick-any | 0x00C3C840 | pick-any | yes | new |
| 0x00C55CD0 | `??1CCodaObjectBase@@UAE@XZ` | pick-any | 0x00C3C830 | pick-any | yes | new |
| 0x00C55CD0 | `??_GCCodaObjectBase@@UAEPAXI@Z` | pick-any | 0x00C3C840 | pick-any | yes | new |
| 0x00C56370 | `??1CCodaObjectBase@@UAE@XZ` | pick-any | 0x00C3C830 | pick-any | yes | HEAD had it |
| 0x00C56370 | `??_GCCodaObjectBase@@UAEPAXI@Z` | pick-any | 0x00C3C840 | pick-any | yes | HEAD had it |
| 0x00C565D0 | `??1CCodaObjectBase@@UAE@XZ` | pick-any | 0x00C3C830 | pick-any | yes | HEAD had it |
| 0x00C565D0 | `??_GCCodaObjectBase@@UAEPAXI@Z` | pick-any | 0x00C3C840 | pick-any | yes | HEAD had it |
| 0x01216210 | `??1CCodaObjectBase@@UAE@XZ` | pick-any | 0x00C3C830 | pick-any | yes | new |
| 0x01216210 | `??_GCCodaObjectBase@@UAEPAXI@Z` | pick-any | 0x00C3C840 | pick-any | yes | new |
| 0x01216250 | `??1CCodaObjectBase@@UAE@XZ` | pick-any | 0x00C3C830 | pick-any | yes | HEAD had it |
| 0x01216250 | `??_GCCodaObjectBase@@UAEPAXI@Z` | pick-any | 0x00C3C840 | pick-any | yes | HEAD had it |
| 0x01216258 | `??1CCodaObjectBase@@UAE@XZ` | pick-any | 0x00C3C830 | pick-any | yes | HEAD had it |
| 0x01216258 | `??_GCCodaObjectBase@@UAEPAXI@Z` | pick-any | 0x00C3C840 | pick-any | yes | HEAD had it |

**Class table 0x012B8B50 (CSalHw, six VT_ACCEPT rows).** The class has no RTTI, and in retail only its constructor at 0x00C557E0, which is no landed row, stores the table; so the kit has no binding line to add and vtgate2 reports
"retail vftable not found" for the six objects that emit it. vtnortti.py read the table at 0x012B8B50 slot by slot: 12 slots, all equal (`logs/vtnortti_<row>.txt`).

**Correction by the coordinator (2026-12-22, 23:45).** The first landing run stopped in step 7d at the funclet row 0x01216210: LEAFEQ.tsv had no line for the base destructor that the unwind funclet jumps to.
HEAD named it `??1CParticleRoot_00c55cd0@@QAE@XZ`; Fable.exe jumps to 0x00C557F0 there, which is `??1CSalHw@@UAE@XZ` in this kit. One line was added to LEAFEQ.tsv; no source changed.

## Landing
- Queue subject: `land: g_OpenAL defined with its real class, and the GameCODA names of the OpenAL device and mixer rows (GEN kit GEN_SDK_5)`
- Body: `The static object at 0x0143BDB0 was defined through a one-byte stand-in class; it is a CSalOpenAL of 0x1B8 bytes now. 23 selves take GameCODA SDK 2.10 names (descriptive, one source; UnloadDLL is a best guess). Every leaf keeps its bytes.`
