# CTCTrespasser::FrameUpdate at 007bb1f0

**Keep the extra-ordinary-definition hold.** No new declaration or call expression tested here reproduced the 960-byte caller as an independent owner. Do not select a replacement from this folder. No name or binding change is needed. The exact ordinary pair in ../deedunit63 remains a coordinated ownership question. The standalone getter must stay separate from any object that already supplies it as an ordinary definition.

## Evidence for the call sequence

PDB.tsv records an independent search for the exact NUL-terminated decorated names of FrameUpdate, GetDeedType and SeeIfAnyOccupantsKnowAboutDeed in Ego_d, Ego_r and FableWin. The offsets identify strings in each file, not runtime addresses. Both original procedure flags in ../../rows/007bb1f0/compatibility/sibling-check63/SOURCE_FLAGS.tsv have fInlSpec clear. The getter is the private const member returning EOpinionDeedType and taking one signed long. The consumer is a private non-const member returning bool and taking long and EOpinionDeedType. The normal x86 member calling convention passes the receiver in ECX. The declaration does not promise that ECX or EDX will survive a call. Changing the return type, access or calling convention would also lose the established decoration.

RETAIL.tsv verifies the direct relative destinations in Fable.exe before normalizing fields. WINDOW.tsv compares the first lookup through the following occupant call. The ordinary reference was also compared to all 960 retail bytes after normalizing the existing relocation positions. GETTER.tsv checks all 44 getter bytes against retail and reports register writes for every decoded instruction. The compiled getter never writes ECX or EDX.

* At +0x29d the caller pushes the previous index from EDX. At +0x29e it installs the receiver from ESI into ECX. The call at +0x2a0 uses operand +0x2a1 to reach 007badd0.
* At +0x2a5 and +0x2a6 it pushes the resulting EAX and the pre-call EDX, then calls 007bb150 at +0x2a7 with operand +0x2a8 and the same receiver. There is no instruction between the calls that can restore the receiver or reconstruct the prior index. This is the constraint on a separate declaration.
* The second getter operand is +0x355. Its consumer uses the result and supplies a different receiver. The first site's register dependency does not apply there.

## New controls

The earlier deed-life tests covered getter pointers, separate result locals, alternate conditions, source ordering and a selectable getter with a validated independent owner. The earlier deed-gates63 tests included ordinary getters that overwrite neither, one or both candidate registers. Their caller changes track those writes. This review changes the typed declaration or the expression for the **consumer** of the return value. It does not add another ordinary method to the caller.

Of 16 controls, 14 compiled without warnings under VC 13.10.3077 /O2 /Oy /W3. All 14 preserve the 39 ordered names, relocation types and addends. Each has one ordinary FrameUpdate, no other ordinary function and no getter definition. Thirteen give the prior external caller's identical bytes and field positions, including calls through typed pointers to both private members. They keep the index in EDI and reload ECX. The second getter operand moves to +0x353.

The remaining data-member pointer expression gives 971 bytes. Although it pushes EDX, it first loads CurrentDeedHandleIndex from [ESI+0x1c] at +0x2a9 and decrements it. At +0x2af it also reloads ECX. This is recomputation, so it cannot account for the retail sequence. Compiler errors C4234 and C2485 record the unsupported explicit __thiscall keyword and noalias attribute. Exception specifications were diagnostic controls only. They made no difference and are not proposed as original declarations.

GRADES.tsv compares the full FrameUpdate body and fields to the two earlier objects. CALLS.tsv contains both getter returns in every compiled control. MANIFEST.tsv pins the per-case production sources, isolated declaration headers and object files. The script evidence.py checks the manifest and the reference instruction evidence. This is a compile and identity study. No new fixture or link success is claimed. The earlier 94,781-case physical tests and duplicate links are documented in ../deed-gates63/README.md. The unchanged 958-byte declaration case already has live coverage in both orders.

For reproduction run probe.py and then evidence.py using the lane virtual environment. Both scripts locate this folder from their own path and keep outputs here. The comparison relies on ../deed-gates63/ordinary and ../deed-gates63/external as read-only references. No shared or selected artifact was modified.
