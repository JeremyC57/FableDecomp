# CXD_C8_EventObjects_1

Base: e418378613351e2c54cee2ad86bd103e35be612e

## Scope

The event script, event and flags account for 32 records. The pending check accepted 19 decisions against 39 ledger lines, covering eight split_unknown and eleven standin addresses. The reservation check returned RESERVED_OK. Thirteen exception cleanups inherit their parent spellings under RP-1. No staged changes or header claims.

## Interfaces

The retail CScriptRoot table 012b463c holds seven pure calls and 00c2c710. The concrete table 012b46fc holds 00c2c750, 00c2c7e0, 00c2cad0, 00c2c970, 00c2c9d0, 00c2c730, 00c2ca40 and 00c2d0a0. The script constructor, event list and flags follow libpk/CEventScript.h. The flag table 012b4630 uses 00c2c590 and 00c2c600 for the primary and secondary mask pairs. The event list at +8 uses 012b46b8, consistent with the comparison slots in UnkeyedLists.

At 00c2c844 the script looks up a driver group through 00c0e950. The script, resolved group and initial ramp value are passed to 00c38570 at 00c2c895. The event stores 012b53b0 with Release at slot 0, ramp target update at slot 1, flag accessor at slot 2 and deleting destructor at slot 3. The release call reaches the same HandleEvent method used by the script destructor. Creation invokes 00c2a7f0 and 00c2bcf0 at 00c2c8ac and 00c2c8b8. Removal calls 00c2a840 and 00c2bd40 at 00c2c92d and 00c2c939 before invoking slot 3 at 00c2c948. The abstract base at 012b53a0 uses the libpk prefix because CEventBase already names unrelated game classes.

## Application boundary

Slot 6 needs a coordinated header correction. The existing header models a CEvent pointer result. The retail call at 00c2ca96 instead reaches 00c2a490, which returns -1 for a duplicate key and zero for a new entry. At 00c2ca9f EAX is saved across unlock. The proposal uses the existing method name and six argument words with a long status. Coordinate both declarations and the factory caller before applying it. The slot 1 arguments retain the header's opaque projection. The constructor receives the resolved group and float value. Isolated VC71 declarations confirmed the mangled spellings.

Coordinate the 00c38410 caller and 00c2c8f0 binder with EventScripts and the 00c38680 wrapper with its parked owner. Recheck caller closure including 00c14ad0, 00c14c40, 00c44a90 and 00c46f40. No independent source changes to those kits are proposed.

| Parent | Inherited cleanups |
|---|---|
| 00c2bcf0 | 012137ff |
| 00c2bd40 | 01213811 |
| 00c2c590 | 01213910 |
| 00c2c600 | 01213922 |
| 00c2c7e0 | 01213952, 0121395a |
| 00c2c8f0 | 0121396f |
| 00c2ca40 | 012139a5 |
| 00c2cfe0 | 01213a80 |
| 00c38470 | 01214762, 0121476a |
| 00c38570 | 0121477f, 01214787 |

## Additional address references

- 00c2cbd0  `??0CEventScript@@QAE@PAUCScriptOwner@@@Z`  
  one-source:libpk/CEventScript.h and retail 012b46fc. Keep the landed constructor and CScriptOwner tag. It stores the owner at +4 and adds this to its +10h registry, with the event list at +8 and flag override at +38h.
- 00c383a0  `??1PKCEventBase@@UAE@XZ`  
  one-source:CEvent tables 012b53a0 and 012b53b0. The unwind of 00c38570 and teardown of 00c38470 restore 012b53a0. Its three pure slots and deleting wrapper identify the virtual event base.
- 00c383b0  `??_GPKCEventBase@@UAEPAXI@Z`  
  compiler. Slot 3 of 012b53a0 restores this table and conditionally frees the receiver. The parallel concrete slot is 00c38680.
- 00c38510  `?GetValue@CEvent@@QBEMXZ`  
  one-source:CEvent tables 012b53a0 and 012b53b0. The CEvent constructor at 00c38570 initializes the +0ch ramp and 00c38600 updates its target. This reads the same value and +3ch angle flag. The +4 event references at 00c44a90 and 00c46f40 use the float result.
