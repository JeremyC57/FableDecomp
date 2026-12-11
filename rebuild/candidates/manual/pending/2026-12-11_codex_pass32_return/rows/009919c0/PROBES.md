# CASoundManager::RegisterSoundBank

The two calls in CMainGameComponent::InitSound pass an unsigned bank ID, three CWideString references and one CCharString reference. The shared CASoundManager header identifies RegisterSoundBank immediately before RegisterAtmosSoundBank in the Anniversary 360 sound manager translation unit. The same header documents the nested CRegisteredBank type and its CVectorMap<long, CRegisteredBank, CKeyPairCompareLess<long, CRegisteredBank> >. The names of the four filename fields and the local variables are descriptive. Retail exposes the copy order and offsets.

The original packet estimate reaches the start of the atmosphere registration function. The actual function ends at 00991C03, after a three-byte return that pops 20 parameter bytes. Thirteen alignment bytes follow. Reapplying all 37 operands to the VC7.1 RTM object reproduced all 579 physical bytes. RESOLVED.tsv lists the targets. The progress calls use -1.0f and two false flags, and the two narrow messages and empty wide string agree with the data at the three retail addresses.

| Source form | Compiled bytes | Result |
| --- | ---: | --- |
| Historical local record, explicit progress temporaries and Add helper | 500 | Previous ungraded draft receipt identified a 579-byte body. |
| Shared nested record, two explicit ReleaseData calls, one for empty input and one for open failure | 610 | The compiler emitted duplicate decrements and shared the final delete operation. |
| Single failure flag initialised true, cleared by a successful open | 586 | The explicit clear polarity changed register allocation in the second half. |
| Direct branch on successful open past a single release | 578 | The first changed byte was at +11F. |
| Initialise the clear flag from IsEmpty, then conditionally open | 597 | The first changed byte was at +11F. |
| Initialise the loaded flag false, assign OpenReadOnly’s return value and release once when false | 579 | Every instruction and operand agrees. |

Both progress statements convert bare literals to CCharString. The second uses the dead file argument slot. CLipSyncDataBank inherits CBankFileAsync::OpenReadOnly(const CCharString&,unsigned long), reached through vtable slot 1 with flag 2. The registered map uses its shared Insert and Update bodies. VC7.1 emits the native re-read of the ordinary Dirty member after the store.

The /Od fixture runs 48 input combinations in standalone and subject-linked mode. These cover both symbol paths, a null string store, allocated empty text, named lip files, open success and failure, last or retained references, and vector append or overflow. The fixture checks event order, data and flags passed to callees, all stored names, reference counts and destruction. The link map identifies the submitted object as the selected implementation. The registration object emits no vtable.

The complete include-tree replay rebuilt this function and all 32 companion sources. The combined fixture links those 33 production objects and registers 67 ordinary and atmosphere banks in permuted ID order. It checks sorted order, each record's filenames and counted handles after every insertion, and the final number of destroyed lip banks. INTEGRATED_SELECTION.tsv identifies the selected owner of each of the 25 family functions present in that executable. Each of the 32 companions also passed a dedicated standalone and selected-object test.
