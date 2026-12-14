# Cache, animation and physics group

I recommend local verification of 0070e2a0 with the staged owners in CONDITIONS.tsv. The production source and selected standalone test are unchanged. This is a grouped proof using the merged headers. It does not mark the frozen tables or tracker clean. Keep the grouped driver from verified/ for physical owner checks. Keep the original individual tests as selectors.

The historical LEAF_MISMATCH picked an emitted copy of CalcInterpolatedMeshAnim. The actual CalcCachedAnims starts at 0070e2a0 and ends at byte 618 inside the 640-byte interval. Its 15 fields in each link reach the matching 004365b0, 0070d940, 00786870, 0099a2e0 and 00a3c350 functions and the stock delete implementation. The separate 0070d940 copy matches 2,395 bytes and 99 fields. The primary grade and PDB evidence are in rows/0070e2a0/PASS33_STATUS.md and PDB_SPELLINGS.tsv. Each staged replacement retains its own BINDINGS.tsv and name evidence. The old five pointer uses had to change together with the getter and setter. Nothing here renames a production symbol.

## Selection and physical checks

Use SUMMARY.tsv for per-order counts. COVERAGE.tsv checks each selected body from the primary and 34 related units against the standalone graded object, including all field names, kinds and bytes. The verified and mesh builds cover all 35 in each order, with two shared entries. Mesh and physics are separate executable tests. They do not go in the cache test link. The 005508b0 deleting entry is already emitted in the group. Its standalone unit remains useful for individual grading.

* verified contains the 75 optimized units and two test providers. Each order matches 103 mapped functions, 13,588 bytes and 316 fields. All eight tables and 29 slots resolve to production or stock runtime targets. The tests execute 8,192 cache scenarios, 8,192 stable sorts with duplicates and arrays up to 96, 5,456 resource moves and 2,722 queued requests per order. GetInterpolatedMeshAnim at 0070e650 is retained in both maps with its actual UpdateCachedAnims and SetInterpolate destinations. Its forwarding cases are in its independent test.
* mesh links the actual GetMesh, IsFinished, WaitUntilFinished and BuildMesh with the corrected bank and resource methods. The 19 checked functions have 1,656 bytes and 60 fields per order. Each order executes 8,192 builds with polling, waits, disabled streaming, file count blocks, result refcounts and previously linked or unlinked resources. The builder's old three mismatches now land on 009fc4f0 twice and 009fc440 once. The 009d5b60 operand at +0x16 calls the 00a62920 lock constructor from the parent bankwait correction. The camera caller 007e30a0 at +0x59 is separately aligned in owner-checks/CALLER_ALIGNMENT.tsv. That caller is outside these two executables.
* physics is a second 8,192-case test per order with a controlled BuildMesh. It isolates already loaded meshes, progress text, waiting and resource moves using the real list methods. The test-first literal supplier changes for the asset wait string. The physical string contents are identical.
* STATIC.tsv checks all 37 operands per order for the local vector, guard, cleanup registration, callback and free. It includes the six previous CACHE_LOCAL_STATICS.tsv checks. The guard is the word immediately after the three vector pointers. The historical 004012bc split is in rows/0070e2a0/compatibility/stock-crt/CRT_REGISTER.md. The original and new caller both use _atexit and both local links bind LIBC:onexit.obj.

The production comparisons in COMPARED.tsv cover all 607 emitted functions across 70 original animation group objects. ANONYMOUS.tsv shows the two changed private namespace identifiers for 0099a2e0 and 009cc240. Only their compiler-generated file hashes moved. Headers or flags already changed in the staged owners must travel with those owners. No object bytes or relocation data were edited.

## Controls and boundaries

The original direct driver uses many service doubles and is a standalone test only. family retained a 44-byte /Od deleting destructor at 004664e0 in test-first order instead of the 31-byte production body. entry introduced independent fixture storage for the two release observer slots and included the additional interpolation path. It exposed a second mismatch for 007108e0 in the reverse order, 47 bytes instead of 30. complete used the corrected 00a3bf10 with the declaration of the complete transition destructor. A test-first vector push_back still selected a 242-byte test copy at 00711080. verified supplies the same iterator inputs in a fixed array for the independent sort test. The production cache still uses the original vector. Both orders now select matching deleting destructors and vector helper. Retain the earlier artifacts only as negative controls.

BOUNDARIES.tsv enumerates every field supplied by a driver, including service globals and test data. In verified the remaining function doubles provide CalculateSkeletalMorph, MakeOwnCopyOfData, the animation data constructor and the two async allocation services. None serves a primary field or a production table slot. The mesh tests retain services for progress text, beginning a load, file decoding, mesh construction, allocation and threaded I/O. The mapped bodies in UNBOUND.tsv are compiler-generated helpers with no matched production field reaching them. They receive no retail match credit. All six final links use the stock linker with /opt:ref and /opt:noicf and show LNK4078 for the stock runtime .rdata attributes. The production branch check is independent of that link warning.

## Replay

From pass33 run the following after the merged-header grades and parent bankwait objects exist. The first script rebuilds the original family control and supplies the intermediate objects used below. The fixtures compile with /Od /W3 and no exception option. The optimized inputs retain their individual flags. INPUTS.tsv in each final directory pins the objects. The second link reverses all inputs, including tests.

```
../venv/bin/python agent33/wave_cache63.py family
../venv/bin/python agent33/wave_cache_entry63.py
../venv/bin/python agent33/wave_cache_physics63.py
../venv/bin/python agent33/wave_cache_build63.py
../venv/bin/python agent33/wave_cache_audit63.py verified physics mesh
../venv/bin/python agent33/wave_cache_proof63.py
```

BODIES.tsv records each physically selected mapped function and its retail digest. FIELDS.tsv gives the object symbol, supplier and the live and original addresses after resolving each field's encoding and addend. SLOTS.tsv gives the actual live table and function suppliers. The checks compare every remaining byte of the object and loaded function with the original. REVIEW.tsv is empty for each final build.
