# Event state and array ownership

The pass 33 hold at 00C20720 was a failed test link. The replacement test calls the production object directly. It has no replacement state function. Its 851,968 checks cover all 16-bit states and 13 expected values. The original release assertions are inferred and the missing debug diagnostic text is unknown.

## Why the names change

* 00C21BA0 binds the shared CSoundEvent constructor. The array creation at 00C239B0 gives an element size of 180 and pairs this constructor with 00C207F0, the landed CSoundEvent destructor. Both install 012B3674 and check state zero. The earlier CScriptModuleBase::Init reference is the call to 00C20720. The 16-byte CSampleRef at +0x18 is built at 00C25C50 and destroyed by the unwind and the landed event destructor at 00C25CA0. The latter's old C00c25ca0::M label was a one-byte empty placeholder.
* 00C34320 initializes the 64-byte position holder at +0x38. Its first call constructs the already identified CSoundPosition, followed by two float pairs at +0x14 and +0x1c, the pan word and four unit gain and pitch multipliers. The fields agree with the shared event layout and the tracked-parameter reads in 00C213C0. The earlier engine occlusion name disagrees with these uses. CFloatPair at 00C1BD20 is a descriptive name for the two-float constructor, supported by both constant argument pairs and the float argument from 00C364A0. The latter caller also needs the same name. The optional header preserves size and offsets. Two independent default-off recompiles of 00C20390 are in the equivalence directories.
* The table at 012B37DC belongs to CVirtualPlayer inside CSoundEvent at +0x78. 00C35290 is already registered as SetPitch. Slot 2 calls it and returns normalized position and loop count. Release clears the loop count. Finish additionally selects phase 3. Update dispatches through slot 5. These replace the old envelope, Clear, ResetPair and Release labels in the per-address BINDINGS.tsv receipts. Slots 1, 6 and 7 are distinct three-byte returns outside the manifest. Their declarations follow the existing header. Only the parameter byte counts can be learned from those empty methods. Treat them as new companion entries, with no existing self changes.
* 00C239B0 and 00C23BA0 build and release PKCFrallocStatic<CSoundEvent>, previously associated with an event subscription or a table address. 00C22840 already names the Return method and the allocator's own diagnostics identify the template. 00C23BE0 removes the oldest free pointer and 00C23C00 computes its wrapped read index. These are the shared pool ring operations. The old world-map and AI names are unrelated to the callers or data layout.

## Verification and outstanding work

BEFORE_AFTER_FIELDS.tsv and BEFORE_AFTER_PRIMARY.tsv in each existing companion compare both objects, including each relocation kind and addend. Destructor unwind entries use the documented exception-handler rule. The first instructions installing the next tables at 012B37FC and 012B3A9C delimit adjacent tables, even where a simple text-pointer run continues.

EVENT_SELECTIONS.tsv records 20 production bodies in each of the two executable link orders. EVENT_LINKED_SLOTS.tsv reads back 22 pointers per link. Both pool slots and all eight virtual-player slots selected their production implementations. The twelve CSoundEvent methods still use test fixtures in those runs. The event table cannot be credited with full owner verification yet. The pool test checks initialization and destruction, empty and nonempty arrays and both allocation failures with and without the assertion hook. Both integrated runs also drain, refill in reverse order and re-drain each array.


## Additional callers and corrected position setup

* 00C21C20 was Row00c21c20::Object::Initialize. Use CSoundEvent::Initialise as referenced by the manager at 00C12940. The modified 00C12940 passes a CSample pointer through to the existing CSampleRef::Bind interface. The tree uses CSoundSample at the receiving end. The pointer is unchanged. The driver argument is the first 32-bit sample key, followed by group and emitter. The user-data argument is unused. UpdateTrackedParameters, HasPositiveGain, Play and PlayVirtual follow the corresponding methods, including the existing 00C21A50 references. The three slot-9 calls use the event set's lists at +D8, +198 and +1C8, matching the manager-relative displacements after the 0x2C adjustment.
* 00C34370 was labelled as an engine occlusion method. The event passes its position holder, a playback request and voice levels. The nonzero-mode path sets the position and two ranges. The other path changes pan. Both assign all 20 bytes of levels. The four calls to CFloatPair::SetX and SetY prove that the pairs initialized by 00C34320 use the shared CFloatPair type. This supersedes the provisional name SSoundRange. The other caller 00C364A0 still spells the constructor CPair_00c364a0. The +20 request word is forwarded as the second float of the fade range. The FadeEnd label is inferred from this use. No PDB claim is made for these descriptive libpk names.
* LINK_INIT.tsv checks the standalone CheckState in both orders. LINK_UPDATE.tsv instead uses the exact copy bundled with the current UpdateTrackedParameters draft. Each covers 16,384 initialisations per order with the compiled sample bind, reference increment, range setters and holder. The update link executes the null callback path. The standalone tracked-parameter fixture covers callback mutation. LINK_RANGE.tsv checks all 64 result bytes against independently built record images in 16,384 cases per order. The recorded bodies have matching linked instructions and their internal addresses or call operands resolve to the expected offsets or map symbols.
* Neither link mixes the duplicate owners. 00C213C0 has two extra strong methods, so the nine-body update link is evidence only. It cannot be substituted for the separate-object gate.

## Driver and sample overloads

The old 00C12CD0 caller truncated the type of the sample pointer to long.
The driver header and the pointer read at +4 identify CSample*. Both the
six-argument StartEvent and the CSoundEvent::Initialise call now preserve it.
The overload at 00C12CD0 passed 8,192 forwardings. The 912-byte manager
entry 00C12940 passed 65,536 cases with default or supplied parameters,
deterministic draws at both ends of the random range, refusal of existing
events, promotion from priority zero, allocation failure, active and
inactive events, supplied and generated IDs, eight tracking masks, and
pitch spread. The two combined runs enter both real overloads with two
nested lock guards. Each covers 65,536 driver requests and all 56 fields
in the two methods resolve to the map symbols. See AGGREGATE_LINKS.tsv.
The initializer, parameter methods and playback services are fixture
implementations in this specific test.

## Event acquisition

The existing 00C11230 owner is retained. The caller at 00C12940+113
now uses its exact int return, CSoundSample pointer, driver key and
unsigned priority. The bridge follows the CSampleRef::Bind convention
already used by 00C21C20. The libpk driver key is a 32-bit value on
this target. A native 64-bit port will need to preserve key identity.
The old integer sample parameter on StartEvent itself remains replaced
with CSample*, as supplied by the driver. The explicit owner declarations
are confined to the default-off header switches.

At 00C11F00, replace OnKey with AcquireEvent. The call at 00C12A84
passes the priority and StartEvent uses the return as the receiver of
Initialise. The existing caller binding already gives this signature.
The three attempts at +A, +1C and +3F call 00C21DF0. Its entire body
advances to the event pool at set+30h and dispatches to slot 1. The
table at 012B3A94 selects the 00C23BE0 ring pop. This mutates AvailableCount
and returns an event pointer or null. Thus the older IsBusy name and
integer return are misleading. Use TakeFreeEvent, a descriptive libpk name.
Retire both old IsBusy bindings, including the stale CPanelItemSet one.
The 00C21E60 FindItem and 00C21620 Stop targets retain their existing
owner spellings. Retire the old CPanelItemSet alias of FindItem too.
The 00C11F00 and 00C21DF0 BINDINGS files and ACQUISITION_NAMES.tsv record
the affected symbols. There are no changes to the virtual slot or pool
method identities in this proposal.

The 00C21DF0 fixture checks 8,192 dispatches at the actual pool offset.
The 00C11F00 fixture checks 16,384 acquisition and failure paths, then
runs again in each order with TakeFreeEvent linked. Each chain link adds
both StartEvent overloads. Its 65,536 cases include success on attempts
one, two and three, complete failure and both victim outcomes. These
links select four production bodies. All 62 fields in each linked chain
resolve through the executable map. See 00C12940/AGGREGATE_LINKS.tsv.
The slot callback, CheckExisting, UpdateItems, FindItem, Stop and the
initializer are fixtures in these links. The separate pool suite tests
the actual ring operation. Do not count the other event holds as cleared.

## Additional state callers

The existing 00C21A50 binding identifies IsPlayingVirtual. At 00C207A0, CheckState(-1) precedes the comparison of State at +0xAC against 5. The result is a full integer. Use long as in the existing caller and shared declaration. Retire the address-suffixed alias in 00C21620 together with that caller.

The old theme label conflicts with the manager argument and state 2. At 00C21A20 the same event calls CheckState(2), StopWaitingForData at 00C20920, then Play at 00C21780. The middle call retains ECX across CheckState. The earlier stdcall declaration lost the receiver. ResumeAfterData describes that sequence. Coordinate the caller at 00C11950 before switching its binding.

See compatibility/state-unit/README.md. All four historical aliases of CheckState now have tested replacements. Strong definitions in older files and indirect owners remain under review.

## Corrected pool selection and expanded event checks

The original event0 record for 00C22840 selected the first eligible linked symbol in its object. That was the 11-byte CString constructor at 00401000 with one field. The actual PKCFrallocStatic<CSoundEvent>::Return body is at 00401010 in event0 and 00401B50 in event1. Both images select 00c22840.obj through pool slot 0. Each copy has 222 bytes and 19 fields. Only the event0 line required correction. The report generator now selects the explicit intended symbol and checks its supplier. The original 20 named methods were rechecked against both executables, 1,567 bytes and 89 fields per link. See compatibility/event-slots/RETURN_CORRECTION.tsv and the three ORIGINAL receipts.

The earlier event0 and event1 runs still use test event methods. In the expanded compatibility/event-slots links all 22 slots resolve to measured production owners. The event table can be supplied by the constructor or the joint destructor object. Each of six links verifies 63 production functions, 3,616 bytes and 179 fields. The reduced proposal keeps seventeen same-class strong functions together and fourteen independently compilable event methods separate. See compatibility/event-slots/README.md for the model-only CEventPlayer prefix, real Update caller, fixtures and remaining source ownership work. These are supplemental checks pending joint ownership review.

## Combined state ownership

The later event-owners audit found 31 frozen files defining CheckState. Removing the definition changed seventeen primary methods. The selected group in compatibility/event-full replaces every one of the 31 files and uses one 24-member same-class unit for the methods that need joint compilation. All nine internal mismatches in the earlier minimal edits have been reconciled. Both full links select 90 measured production functions, 6,900 bytes, 377 address fields and 22 virtual slots. Each runs 10,240 event lifetimes. See its README.md, CHECKSTATE_REPLACEMENTS.tsv, INCOMING.tsv and EXTERNAL_NAMES.tsv. The Option S decision and outstanding external names are still open. The 63- and 75-body links are additional controls.


## Manager link and corrected provider inventory

See compatibility/event-managers/README.md for the current largest active proof. The 31 earlier plain-name providers plus three address-suffixed CheckState copies bring the provider count to 34. The 00C207A0 replacement was already present. The new 00C20F20 and 00C20F40 queries need the same unit and retain distinct addresses from 00C207A0. Both links resolve all 48 direct CheckState fields from 41 methods, including 00C21C20, to a single 43-byte implementation. Both exercise the 00C26DE0 to 00C11950 to 00C21A20 stream completion path. The 26-member unit remains an Option S proposal. The external caller and unresolved service limits are recorded there.
