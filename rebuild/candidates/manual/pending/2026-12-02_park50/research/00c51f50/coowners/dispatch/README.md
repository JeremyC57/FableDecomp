# Retail EAX dispatcher and effect slots

GameCODA 2.10 names CCodaEAX::EAXSet, CCodaEAX::SetEAX4FXSlot and CEAXListener::EAX4FXSlot in both supplied SDK archives. The signedness of the retail property methods' 32-bit return remains inferred. See the adjacent properties directory for compiler profiles, map evidence, original SDK signatures and the shared header patches.

The 9,204-byte dispatcher selects the original EAXGUID enum and reproduces all 61 COFF relocation positions. Its independent fixture links the production dispatcher and exercises 176 EAX3/4 property operations. The additional three-object native executable resolves the dispatcher, source and listener property operations from their real objects and passes 3,168 scenarios.

The 76-byte slot adapter always supplies an empty change list to the listener and forwards the reported list to ProcessChanges, including failure returns. The native fixture checks this ordering and both data pointers in 24,576 scenarios. The 1,552-byte listener fixture checks dispatch, parameter size, commit and deferred behavior across all 32 effect and slot ids. Each of the three fixture-only links fails on the production symbol. Their projected API labels still require reconciliation with older catalog callers.

The selected 2,288-byte SetEAX4Buffer also runs with both physical EAX4 setters, ProcessChanges, EAXSet and the two EAX3 property implementations. Each object order passed 772 scenarios. The fixture checks changed and unchanged cached values, setter and commit failures, and successful traversal of a two-node change list into the source and listener caches. Omitting the selected object leaves one unresolved external. The map identifies which physical object supplies each shared inline member in each order.
