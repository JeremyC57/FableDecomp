# GameCODA EAX source properties

The GameCODA 2.10 SDK archive has SHA-256 f5014ed0becfc4efc01866adc989c1837583fbd210ab3aed28999463c3e6c2d9. SDK_CALLS.tsv records symbols and call relationships extracted from the release COFF archive. The debug archive also defines these methods. The 2,288-byte retail SetEAX4Buffer calls SetEAX4Source, which calls EAX4Source and ProcessChanges. The retail ProcessChanges forwards buffer and listener properties through EAXSet, just as the SDK does.

Three replacement implementations use the shared engine headers. VC7.1 13.10.3077 matched 76 bytes for SetEAX4Source, 1,164 for ProcessChanges and 1,184 for EAX4Source. Each test links the actual production object. The first tests null sources, failures and commit forwarding. The second checks all 22 buffer and 25 listener changes, including flag save and restoration. The third checks the 28 EAX4 property cases and deferred, invalid and failed operations.

The current owner and caller names differ at 00C51F00, 00C51A20, 00C68510 and 00C4F600. At 0143BB70 the branch already records two competing global identities. Before landing the source unit, reconcile the earlier owners and the voice caller without adding a spelling at a different physical address. The SDK stores some fields at different offsets from the game. The native version determines the layout.
