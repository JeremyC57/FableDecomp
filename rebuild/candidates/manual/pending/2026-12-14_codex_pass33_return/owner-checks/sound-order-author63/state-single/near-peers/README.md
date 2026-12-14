# Can 00c20720 replace all previous providers independently?

**Keep the independent 43-byte CheckState on hold.** Replacing the old bodies as a set is possible with a single ordinary CheckState inside the existing ../../../eventunit63 proposal. No tested standalone arrangement preserves the previous callers and avoids a second definition. This finding applies to the actual names, register dependencies and 3077 controls below. It does not rule out every other possible source program.

## Replacement boundaries

REPLACEMENTS.tsv lists every old source and hash, the exact old compiled primary name, its new name, the former state symbol and extent, and the single proposed provider with hash. The old_leaf_hint column preserves short source hints separately from old_leaf. Original names come from event-owners/FROZEN_STRONG.tsv, uniquely by source and known primary extent, or event-managers/SUFFIXED_COPIES.tsv for the three renamed queries. These sources are under rows/00c20720/compatibility/. The former 34 copies were strong. Thirty use the current non-const CheckState spelling, three use an address-suffixed state-type member, and 00c21330 used a const overload. The new 43-byte dispatch replaces earlier stubs or unrelated bodies of 3, 12 or 140 bytes. Thirteen primary names change. Use the full event unit's coordinated records for implementation and ABI evidence.

* Fourteen rows have individual replacement suppliers. These need no further ownership change in this test. The integrated inputs verify their selected primaries.
* Eighteen of the remaining twenty issue CheckState calls directly. The other two are 00c21330 and 00c21360, with GetMode fields at +4 and +1 respectively. Their old objects defined copies of the mode getter and the state check. GetMode reads the state check's ECX on return. The field columns identify these dependencies. Multiple direct state calls can have different lifetimes, as at 00c21620. See ../CALLS.tsv and ../REGISTERS.tsv.
* The 21st existing unit method is 00c21a20. Its old state alias was a theme dispatch. It still needs the corrected state name. The original group also proposes four new methods besides 00c20720. The 20 former suppliers alone are already enough to reproduce the failure. Deferring those four proposed methods has no benefit for this set.

## Controlled builds

SUMMARY.tsv and GRADES.tsv cover 48 owner builds and 1,116 function comparisons. prior uses just the twenty former providers. old uses the 21 existing event methods. defer includes all but the tracked-parameter method and all uses the complete 25-method caller group. The separate 00c20720 is always excluded from those counts. A CheckState definition is then added per control. decl uses only its declaration, select uses an inline body, outline adds the guarded noinline attribute to that inline body and strong uses an ordinary body. The comparison requires exact code and ordered relocation names, kinds and offsets. Only same-section local labels are compared by their target offsets.

The 20-member group and complete caller group were tested at /O2 /Oy /W3 and with /Ob1, /Ob0, /d1BnoWorkList or /Z7. The 21- and 24-member groups were checked at normal flags. The number of exact historical primaries in every non-ordinary control was zero of twenty. The ordinary controls restored twenty of twenty in every run. At normal flags, all 25 in the full group match when the ordinary CheckState is present. /Ob0 changes the tracking function itself. These extra flags are diagnostic only. The published candidate still uses the normal flags.

## Twelve actual link attempts

DECISIONS.tsv lists each attempt. METHODS.tsv and FIELDS.tsv cover 454 selected bodies and 2,054 loaded operands across the six successful links. The integrated cases reuse whole0's input set, replacing its one combined event object by two objects. Both production orders are tested with exercise.obj last, following that test's ownership constraints. The earlier fixture overlap caveat in eventunit63 still applies. The standalone two-input pair reverses every input. No duplicate symbol was accepted.

| Pair of inputs | Result in both production orders |
| --- | --- |
| Ordinary standalone, declarations in 25 callers | Tests pass, 113 bodies and 499 fields each. The standalone owner gets all 48 direct calls. All 25 caller bodies differ, including the twenty prior providers. |
| Ordinary standalone, ordinary combined method | LNK2005 for CheckState only, followed by LNK1169. |
| Ordinary standalone, selectable combined method | The same LNK2005 and LNK1169. |
| Selectable standalone, ordinary combined method | The same LNK2005 and LNK1169. |
| Selectable standalone, selectable combined method | Tests pass, 113 bodies and 525 fields each. Both 43-byte copies are exact. The selected owner reverses. Only 35 state calls remain direct. All 25 caller bodies differ. |

selectable/ also contains the direct two-input tests of that standalone alternative. Both pass 851,968 cases. It uses a private header overlay and an internal C++03 reference naming only the leaf, which the linker discards. The two selectable inputs share the same class body. The remaining caller expressions include additional inline expansions. The full tests in each successful 90-input image report 16,384 initialise and stop cycles, 5,377 manager updates, 65,536 states and 10,240 event scenarios. They are useful behavior checks. They cannot offset a changed primary. The inherited mixed .rdata warning LNK4078 is retained.

Use ../venv/bin/python from pass33 with agent33/nearstate63.py, neartable63.py, nearphysical63.py, nearselection63.py and nearverify63.py. No alias tables or production files were changed. If the coordinator accepts Option S for this packet, use one physical 00c213c0.obj for the 26 original methods, retaining the fourteen separate suppliers. Do not additionally link either standalone state proposal. Otherwise preserve the existing holds.
