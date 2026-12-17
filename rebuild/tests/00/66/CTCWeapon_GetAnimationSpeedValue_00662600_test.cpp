#include <cstdio>
// Behaviour test for 0x00662600: CThingCreatureBase::GetApproxMaxMeshHeight() const holds a counted copy of the base def pointer (+0x70) around the read
// of the base def's ApproxMaxMeshHeight (CThingBaseDef +0x64); the copy's release runs the def's slot 1 when the count reaches zero.
struct Def { virtual void v0() {} virtual void Release() { released = 1; } int ref; char pad[0x64 - 8]; float ApproxMaxMeshHeight; int released; };
struct Ptr { Def* p; Ptr(Def* q) : p(q) { if (p) ++p->ref; } ~Ptr() { if (--p->ref == 0) p->Release(); } Def* operator->() const { return p; } };
struct Creature { char pad[0x70]; Def* PBaseDef; Ptr GetPBaseDef() const { return Ptr(PBaseDef); } float GetApproxMaxMeshHeight() const { return GetPBaseDef()->ApproxMaxMeshHeight; } };
int main() {
 Def d; d.ref = 1; d.released = 0; d.ApproxMaxMeshHeight = 3.25f; Creature c; c.PBaseDef = &d;
 if (c.GetApproxMaxMeshHeight() != 3.25f || d.ref != 1 || d.released) { std::printf("FAIL\n"); return 1; }
 d.ref = 0; if (c.GetApproxMaxMeshHeight() != 3.25f || !d.released) { std::printf("FAIL\n"); return 1; }
 std::printf("PARITY_OK\n"); return 0;
}
