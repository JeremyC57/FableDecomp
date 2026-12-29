// CThingFilter_IsLyingDown::operator()(const CThing&) const -- true for a creature in the lying-down mode.
// Leaf: ??RCThingFilter_IsLyingDown@@QBE_NABVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006A7400. Name: Ego_r.pdb and FableWin.pdb. Callee: NCreatureMode::IsLyingDown(const CThing&) 0x0085F2B0
//   (__fastcall, the thing in ecx).
class CThing;
namespace NCreatureMode { bool __fastcall IsLyingDown(const CThing&); }
class CThingFilter_IsLyingDown {
public:
    bool operator()(const CThing& test_thing) const;
};

bool CThingFilter_IsLyingDown::operator()(const CThing& test_thing) const
{
    return NCreatureMode::IsLyingDown(test_thing);
}
