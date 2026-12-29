// Leaf: ?GetSizeofClass@CVillagePeopleDef@@UAEKXZ
// Size mode: 0x004525E3 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
class CVillagePeopleDef { public: char pad[0xc0];
    public: virtual unsigned long GetSizeofClass();
};

unsigned long CVillagePeopleDef::GetSizeofClass()
{
    const CVillagePeopleDef* self = this;
    (void)self;
    return 0xC4;
}