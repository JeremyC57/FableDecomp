// Leaf: ?GetSizeofClass@CHeroStatsDef@@UAEKXZ
// Size mode: 0x0045617C is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
class CHeroStatsDef { public:
    virtual unsigned long GetSizeofClass();
};

unsigned long CHeroStatsDef::GetSizeofClass()
{
    return 0x138;
}
// Flatten route (flatten_pilot v4, NF324): CHeroStatsDef_GetSizeofClass -> CHeroStatsDef::GetSizeofClass, the RTTI-placed PDB member; class model: the row's local class model.
