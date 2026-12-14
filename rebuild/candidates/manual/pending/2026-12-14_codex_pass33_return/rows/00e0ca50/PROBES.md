# Undead Rising firefly

Both debug builds identify the private virtual Main method of the nested Firefly class. The retail code ends at 00E0CF16 inclusive. Nine padding bytes separate it from the next factory. The earlier selectable-copy hold came from optimizing the assignment for size. That produced 51 bytes where 008AB980 needs 74. The ordinary implicit assignment instead gave a 1,151-byte primary. A single inlining threshold cannot keep the colder destructor call and expand only the third assignment. The 85 threshold also leaves two assignment calls.

The shared script assignment already expands in the Kraken opt-in. With that definition visible, the first spawn alone needs an out-of-line assignment. AssignSpawn takes the new handle by const reference, preserving the returned object's lifetime until the end of the full expression. Its depth-zero scope covers just the assignment. Applying that depth to the whole expression also kept GetPos out of line. The unbounded forwarding control produced 1,287 bytes. No extra factory is needed. All 1,223 bytes, 57 fields and 11 registered copies now compare equal, including the 74-byte assignment and the 20-byte CTimer destructor.

The separate production object passed 6,300 scenarios. It also passed with the fifteen CScriptThing ports and timer owner in both link orders. The maps in compatibility show that reversing the order changes which timer implementation is selected. Both are equal. SCRIPT_SLOTS.tsv records all 79 targets and PDB evidence. Slot zero uses the compiler's scalar deleting fallback. The class descriptor reached from the table at 01238C8C reads .?AVCScriptThing@@. The next word is text. The old MsgIsKilledBy self record is stale even though the landed source already has the right definition.

Apply the 15 proposed slot registry and source units in SCRIPT_SLOTS.tsv together with 00CD4470. The timer's other legacy caller 00D1CBD0 remains under review.

## Integrated fixture review

The original test had 89 nonselectable overlaps. All are now inline. The two 16-port builds pass in both orders, as do the two builds adding the actual 00F35B30 and 00CB7940. In those builds GetParentScript prepares the stop flag before the real query, including a null pointer when cancellation is disabled. The standalone and four integrated traces agree for all 6,300 inputs each. All 79 linked entries in each image and 109 selected code bodies across the five links were checked. Apply the script and timer units with the active thread changes.
