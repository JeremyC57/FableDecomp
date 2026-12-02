# Header provenance hold

GetRandomCard matches all 465 primary bytes after relocation masking. All 85 physical virtual slots and the four slot-zero destructors agree with the explicit empty constructor profile. The implicit CCardDef constructor also gives an exact primary but emits 54 bytes for the physical 28-byte deleting destructor. Replacing an implicit constructor with a user-provided empty constructor can change value-initialization. The original declaration needed to justify that header change remains unverified. The candidate and header patch stay in this folder.

The name gate passes. The three differing unreachable copies each have a previously landed identical witness. Their evidence is local under the WFM2 rule for existing copies. The shared T3 queue received no entries.
