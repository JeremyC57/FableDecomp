// public: virtual void * __thiscall CTCCameraPointScripted::`scalar deleting dtor'(unsigned int)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0075F290.
// Leaf: ??_GCTCCameraPointScripted@@UAEPAXI@Z
#pragma optimize("", on)
class CTCBase { public:
    CTCBase();
    virtual ~CTCBase();                 // 0x00686830
};
class CTCCameraPointScripted : public CTCBase { public:
    CTCCameraPointScripted() { }
};

// CTCBase's constructor stays declared only, so no class table of the base is emitted here.
// The new-expression emits the class table, and with it the compiler's scalar deleting destructor.
namespace {
void* MakeOne() { return new CTCCameraPointScripted; }
}
