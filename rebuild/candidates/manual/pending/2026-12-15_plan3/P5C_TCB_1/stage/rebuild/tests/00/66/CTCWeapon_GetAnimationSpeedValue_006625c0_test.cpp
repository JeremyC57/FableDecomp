#include <cstdio>
// Behaviour test for 0x006625C0: CThingCreatureBase::GetNominalMeshRadius() const holds a counted copy of the base def pointer (+0x70) around the read
// of the base def's MeshRadius (CThingBaseDef +0x60); the copy's release runs the def's slot 1 when the count reaches zero.
struct Def { virtual void v0() {} virtual void Release() { released = 1; } int ref; char pad[0x60 - 8]; float MeshRadius; int released; };
struct Ptr { Def* p; Ptr(Def* q) : p(q) { if (p) ++p->ref; } ~Ptr() { if (--p->ref == 0) p->Release(); } Def* operator->() const { return p; } };
struct Creature { char pad[0x70]; Def* PBaseDef; Ptr GetPBaseDef() const { return Ptr(PBaseDef); } float GetNominalMeshRadius() const { return GetPBaseDef()->MeshRadius; } };
int main() {
 Def d; d.ref = 1; d.released = 0; d.MeshRadius = 1.5f; Creature c; c.PBaseDef = &d;
 if (c.GetNominalMeshRadius() != 1.5f || d.ref != 1 || d.released) { std::printf("FAIL\n"); return 1; }
 d.ref = 0; if (c.GetNominalMeshRadius() != 1.5f || !d.released) { std::printf("FAIL\n"); return 1; }
 std::printf("PARITY_OK_006625c0\n"); return 0;
}
