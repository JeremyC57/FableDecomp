# FILTER_SHOTFIRED: 00809210 is CThingFilter_ShotFiredByThing, not a second NoiseCameFromThing
Nothing was compiled. One row edited, no header change.
- Name `??RCThingFilter_ShotFiredByThing@?A0x..@@QBE_NABVCThing@@@Z`: Ego_r.pdb 00802AB0 and FableWin.pdb 024DD0A0 (both read), symbol map CAND. The body tests interface 0x77 = TCI_SHOT_DEFINITION and compares its +0x28 pointer (NThingShot::CTCShotDefinitionBase::PShooter) with the filter's Thing.
- Retail callers: 0080A550 (landed, inverted call through unary_negate), and the Bind5 and unary_negate copies at 00809D32 and 00809535 (no landed rows). The landed binder 0080A550 and the caller row 00803D60 already have the class in an anonymous namespace with this spelling.
## Edits
- 00809210: replace the class by the one of 0080A550 lines 115-124 (anonymous namespace, base std::unary_function<CThing,bool>, private `CThing* Thing`), parameter `const CThing&`. PeekTC is then called on a const thing: if the header has only a non-const PeekTC, cast as 0080A550's constructor does. Same bytes expected.
- tables: the ?A0x hash is the compiled object's; kit tables take it from the build.
## Seen beside it, not edited here
- 006A81F0 is the real CThingFilter_NoiseCameFromThing::operator() and defines the `PAVCThing` form; its binder 007461C0 and the copy in 00744FB0 use the right `ABVCThing` form. After this kit only 006A81F0 owns the wrong spelling, so its respell (parameter `const CThing&`) is a one-row follow-up. It is on no list of mine.

STATUS: READY TO TRY (compile 00809210: 82 bytes, self with the anonymous-namespace class)
