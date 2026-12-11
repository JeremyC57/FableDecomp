// Flags: /EHsc
// The 8-byte child is the first local cleanup in DecodeXboxAdpcm's .text$x.
// Compile the single parent translation unit once when linking both assigned rows.
#include "../00c425e0/00c425e0.cpp"
