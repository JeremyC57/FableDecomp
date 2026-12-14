## Tracked parameter trials

The handoff identified a test compilation failure. Removed the external setter translation unit, set the shared callback field directly, and observed the final position via the inline GetValue fixture. The separately linked test checks 4,096 cases including callback mutation and setter order.

Stock baseline has exact 415, 11 and 43 byte sections. Marking both upstream members inline reduced the strong count but produced 419 and 15 bytes for the subject and getter. Adding the noinline attribute to those inline members retained the same differences. Reverted both changes for the working copy. Exact grouped text remains on hold for duplicate strong functions and incoming names. Never integrate this object alongside separate strong CheckState or GetMode owners.

The four setter fixtures are now selectable and called in a reset-image setup test. The standalone production link passes all 4,096 cases and 53,632 checks. A control with only CheckState inline still gives the longer getter. With only GetMode inline, the getter is exact but the main function still grows to 419 bytes. Changing /Ob, /Gy and debug info did not solve both requirements. The 415-byte version is retained as evidence, pending a way to preserve the known callee clobbers without extra strong functions.
