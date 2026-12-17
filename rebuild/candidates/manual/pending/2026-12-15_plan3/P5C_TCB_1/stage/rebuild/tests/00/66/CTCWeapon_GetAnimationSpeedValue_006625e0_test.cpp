#include <cstdio>
// Behaviour test for 0x006625E0: CThingCreatureBase::GetNominalMeshHeight() const holds a counted copy of the base def pointer (+0x70) around the read
// of the base def's MeshHeight (CThingBaseDef +0x5C); the copy's release runs the def's slot 1 when the count reaches zero.
struct Def { virtual void v0() {} virtual void Release() { released = 1; } int ref; char pad[0x5C - 8]; float MeshHeight; int released; };
struct Ptr { Def* p; Ptr(Def* q) : p(q) { if (p) ++p->ref; } ~Ptr() { if (--p->ref == 0) p->Release(); } Def* operator->() const { return p; } };
struct Creature { char pad[0x70]; Def* PBaseDef; Ptr GetPBaseDef() const { return Ptr(PBaseDef); } float GetNominalMeshHeight() const { return GetPBaseDef()->MeshHeight; } };
int main() {
 Def d; d.ref = 1; d.released = 0; d.MeshHeight = 2.0f; Creature c; c.PBaseDef = &d;
 if (c.GetNominalMeshHeight() != 2.0f || d.ref != 1 || d.released) { std::printf("FAIL\n"); return 1; }
 d.ref = 0; if (c.GetNominalMeshHeight() != 2.0f || !d.released) { std::printf("FAIL\n"); return 1; }
 std::printf("PARITY_OK\n"); return 0;
}
