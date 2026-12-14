# NScript::CV_AmbushScamScript::GetTrickster

The original holds concern the vtable and NullString. SCRIPT_TABLES.tsv
checks both emitted tables, all 80 slots, the two weak deleting fallbacks
and RTTI. The test exercises the optimized row on 15,552 cases covering three
candidates in each of six states, every list length, both morality choices
and every possible termination point. It checks the ordered calls, reference
counts and strings. All seven links pass. LINK_SELECTIONS.tsv checks the
15 CScriptThing corrections in both orders and the combination with five
string getters plus the real NullString definition. The selected GetDataString
copy agrees with 004AA900 including both operand identities. Both extended
links select protected NullString from 01224C50.
Keep the complete NullString and active-thread caller sets together.

## Literal expansion and owner checks

The old pick-any CCharString equality body occupied 53 bytes. The comparison
at 00419EE0 uses 39 bytes with a tail call to 004115A0. Forcing the latter
shape into the expression also changed the script. Both scripts now share
the literal expansion in fable_string.h, behind a default-off switch.
ScriptTextEquals is an internal source helper for the three expanded
expressions. Its friend declaration lets it test protected PStringData
without changing the field access. It has no retail address, exported
symbol or registry entry. The CCharString operator keeps its original
name and definition. No production object emits the
text equality operator. The compiler preserves an unreferenced 43-byte
static helper in each object. It is absent from the production selections
in all seven maps. Only the unoptimized search test calls its own private
copy. Retained external bodies and fields match the previous build. The 88-byte basic string equality and
40-byte Compare bodies match their retail targets.

PHYSICAL.tsv and PHYSICAL_REFS.tsv check code selections and all operands
of the primary and linked companion entries. PHYSICAL_SLOTS.tsv checks the
80 live vtable entries in all seven executables. The literal0 and literal1
links combine the 15 script slots with the five string getters, protected
NullString owner and the real CScriptBase thread check in opposite orders.
The real thread checks use a stable process state. The isolated fixture
also changes the state at each possible poll. Keep the script ports, all
NullString callers and the 00CB7940 caller group together.

* literal0 passed 3456 cases.
* literal1 passed 3456 cases.
* slots0 passed 15552 cases.
* slots1 passed 15552 cases.
* strings0 passed 15552 cases.
* strings1 passed 15552 cases.
