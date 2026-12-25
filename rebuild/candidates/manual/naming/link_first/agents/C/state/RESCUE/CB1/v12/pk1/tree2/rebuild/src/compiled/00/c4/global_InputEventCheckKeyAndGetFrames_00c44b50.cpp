// naming wave 20 (chunk 687): the +0x80 object is a libpk CPKArray (GetCapacity 0x00C61BC0, descriptive); the other member names stay descriptive
// Leaf: ?AddCell@CAmbientEmitter@@QAEXK@Z
// Naming (kit R1_VISITORS, 2026-12-24): the self was ?InputEvent_CheckKeyAndGetFrames@InputEventOwner@@QAEXK@Z.
class CPKArray
{
public:
    unsigned long GetCapacity() const;             // 0x00C61BC0
    void Add(unsigned long key);
};
class CAmbientEmitter
{
public:
    unsigned char pad00[0x80];
    CPKArray event80;
    void AddCell(unsigned long key);
};
void CAmbientEmitter::AddCell(unsigned long key)
{
    if (key < event80.GetCapacity())
        event80.Add(key);
}