// Leaf: ?Visit@CSoundResourceResetVisitor@@UAEXPAUCSoundResource@@@Z
// 0x00C2A450. Slot 0 at 012b4168 is followed by the deleting destructor. Clears the resource peak at +0xc through 00c377a0 before accumulation by 00c377b0.
struct CSoundResource { void ResetPeak(); };

struct CSoundResourceResetVisitor {
    virtual void Visit(CSoundResource* resource);
};

void CSoundResourceResetVisitor::Visit(CSoundResource* resource)
{
    resource->ResetPeak();
}
