// CRenderManagerCore::~CRenderManagerCore() -- core render manager dtor: uninitialise the system font while it is valid, then ~SystemFont and ~CRenderStateManager
// Leaf: ??1CRenderManagerCore@@UAE@XZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A0B060.
// Identity: Ego_r.pdb ??1CRenderManagerCore@@UAE@XZ; SystemFont is a CSystemFont.
// Callees: CSystemFont::Uninitialise 0x00A6C120, ~CSystemFont, ~CInitBaseClass.
// Shape: `if (SystemFont.IsValid()) SystemFont.Uninitialise();`. The code stands in the file of 0x00A0AFE0, the constructor.
#include "../src/compiled/00/a0/CRenderManagerCore_CRenderManagerCore_00a0afe0.cpp"
