# Sound event state

The fixture now includes the shared event declaration by itself. It calls the separately compiled release code over every possible two-byte state and 13 expected values and compares the whole image after each call. The production body includes all seven dispatch indices and matches 43 bytes after resolving the three local addresses. The exact assertion expressions remain inferred because the release build erases them.

## Additional state callers

The existing 00C21A50 binding identifies IsPlayingVirtual. At 00C207A0, CheckState(-1) precedes the comparison of State at +0xAC against 5. The result is a full integer. Use long as in the existing caller and shared declaration. Retire the address-suffixed alias in 00C21620 together with that caller.

The old theme label conflicts with the manager argument and state 2. At 00C21A20 the same event calls CheckState(2), StopWaitingForData at 00C20920, then Play at 00C21780. The middle call retains ECX across CheckState. The earlier stdcall declaration lost the receiver. ResumeAfterData describes that sequence. Coordinate the caller at 00C11950 before switching its binding.

See compatibility/state-unit/README.md. All four historical aliases of CheckState now have tested replacements. Strong definitions in older files and indirect owners remain under review.

See compatibility/state-native for the extended joint proposal. Both link orders have 18 exact bodies and 30 physically verified fields each. The shared CheckState ownership question remains open.
