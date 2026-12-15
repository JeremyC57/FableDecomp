// CEAXListener::SetEAX4ContextAll(EAXCONTEXTPROPERTIES* value) -- EAX 4.0 EAXCONTEXT_ALLPARAMETERS: validate the record (air absorption -100..0, HF reference 1000..20000, primary slot one of the four FX slots or EAX_NULL_GUID; else last error -2 and -3), then apply it through the four single-field setters, stopping at the first negative result
// Leaf: ?SetEAX4ContextAll@CEAXListener@@AAEHPAU_EAXCONTEXTPROPERTIES@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C67AE0, 288 bytes, thiscall `ret 4`; the next function starts at once (no padding).
// Identity: GameCODA 2.10 CODAApi.lib (release and debug) EAX4Translation.obj defines this method under this spelling (one source: the SDK,
//   rebuild/oracles/descriptive_names.tsv `one-source:gamecoda-sdk`); its only caller is the context dispatcher EAX4Context 0x00C683C0.
// Callees: SetEAX4ContextPrimaryFXSlotID 0x00C64420, SetEAX4ContextDistanceFactor 0x00C645D0, SetEAX4ContextAirAbsorptionHF 0x00C64630,
//   SetEAX4ContextHFReference 0x00C646E0; data EAXPROPERTYID_EAX40_FXSlot0..3 0x012B9468.. and EAX_NULL_GUID 0x012B9438.
// TU: Option S thin row (pass 34 r06): the body is in the unit of owner 0x00C645D0 (same SDK object, EAX4Translation.obj), included below
//   with no code of its own. The distance setter's body in the same TU is what keeps retail's ecx reuse (no reload before the air absorption call).
#include "../src/compiled/00/c6/CEAXListener_SetEAX4ContextDistanceFactor_00c645d0.cpp"
