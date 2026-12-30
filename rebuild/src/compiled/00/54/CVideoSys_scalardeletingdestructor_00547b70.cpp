// Leaf: ?CVideoSys_scalar_deleting_destructor@@YIPAXPAUCVideoSys@@HI@Z
struct CVideoSys { public: ~CVideoSys();
    void* vftable;
};


void operator delete(void*);

void* __fastcall CVideoSys_scalar_deleting_destructor(CVideoSys* sys, int edx_unused, unsigned int flags)
{
    sys->CVideoSys::~CVideoSys();
    if (flags & 1)
        operator delete(sys);
    return sys;
}