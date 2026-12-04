// BuildRings has no separate entry point worth stubbing: the 0x00F3E120 fixture runs it through FindBestStartVertex (its
// caller at the two ring-building sites) on 18 native meshes; the fixture does not call GenerateTriangleListAndStrip.
#include "../tests/00/f3/CTriangleStripifier2_FindBestStartVertex_00f3e120_test.cpp"
