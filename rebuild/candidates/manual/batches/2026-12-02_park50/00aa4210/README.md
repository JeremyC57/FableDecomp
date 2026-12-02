# C3DQuadricBasedMeshOptimiser::BeginOptimisation

The original constructor takes its mesh file by reference. The caller builds a 16-byte QuadricOptimiserInternals::COptimisedMesh, passes ten named COptimisationParameters fields to its Initialise member and returns the object through a counted base pointer. Recompiling with the shared engine types reproduces all 211 retail bytes after relocations. Its 11-byte DeleteData and 103-byte Reset also match.

The separate fixture constructs a real mesh file and optimizer. It verifies file identity, all ten initialisation parameters and reference ownership across a copy for 129 quality values. Linking it alone leaves BeginOptimisation as the sole unresolved member. The 40-object comparison grew to 41 objects with the constructor and both owner ports and introduced zero duplicate symbols.
