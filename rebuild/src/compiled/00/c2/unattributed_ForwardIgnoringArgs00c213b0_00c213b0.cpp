// CSoundEvent::ForwardIgnoringArgs_00c213b0(long) -- calls the member method @ 0x00C206E0; the 1 argument(s) are not forwarded
// Leaf: ?GetPlaybackKind@CSoundEvent@@UAEJPAUCSoundEventManager@@@Z
// Descriptive: libpk has no PDB record; the name and its basis are in rebuild/oracles/descriptive_names.tsv.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C213B0, oracle length 8 bytes.
// Grade: candidate -- generated for a repeated body shape and graded in the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); the batch README records the lane verdict.
//
// Retail bytes:  call 0xc206e0 ; ret 4
// Tiny-body shape `ForwardIgnoringArgs` synthesised from the instruction pattern (the class comes from the
// manifest label when it is a plain class name, else the method is landed under a descriptive
// placeholder); member names are descriptive. 
struct CSoundEvent {
    long GetPlaybackKind();                // 0x00C206E0
    virtual long GetPlaybackKind(struct CSoundEventManager* manager);   // vftable slot 10
};

long CSoundEvent::GetPlaybackKind(CSoundEventManager*)
{
    return GetPlaybackKind();
}