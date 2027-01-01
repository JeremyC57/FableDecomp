// CEngineWaterRenderer::SetupBackgroundShaderConstantsAndFog() -- set up the background water shader state: the four background bone matrices, then (high-end water) user constant 3 from the bump factor or (low-end) pixel constants 5/6 from two static colours, the second modulated by the lighting theme colour; finally the inlined CShaderRenderManager::PrepareForRender(0x604)
// Leaf: ?SetupBackgroundShaderConstantsAndFog@CEngineWaterRenderer@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B7F0F0, length 704 bytes (+ int3 padding), plain `ret`.
// Name: Ego_r.pdb and FableWin.pdb (private). The name is proven by the two function-local statics: RenderBackground 0x00B76BC0 has the body in place and reads
//   the same three addresses 0x01437888, 0x01437898 and 0x014378A8.
// Shape: the theme colour product is a named CRGBFloatColour local built BEFORE pixel constant 5 is set, and is handed to
//   constant 6 through a C4DVector(const CRGBFloatColour&) conversion temporary: retail keeps both (z/w go through the
//   product's frame slots, x/y straight to the C4DVector) -- a C4DVector product local, by-value parameters or a user copy
//   ctor all store the product once. Float pool: -0.5f @ 0x01238798.
// Option S thin row: the unit is the row of RenderBackground 0x00B76BC0, which has this function in place; both share the two statics light_dot and colour.
#include "../src/compiled/00/b7/CEngineWaterRenderer_RenderBackground_00b76bc0.cpp"
