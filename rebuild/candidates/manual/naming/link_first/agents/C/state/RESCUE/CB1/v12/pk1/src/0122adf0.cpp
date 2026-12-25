// Leaf: ?GlobalMethodTailThunk_0122adf0@@YIXXZ

extern class CDefaultAllocator g_DefaultAllocator;                 // 0x0143BB34
class CDefaultAllocator {
public:
    virtual void v00();
    virtual ~CDefaultAllocator();                                  // 0x00C16620
};
void __fastcall GlobalMethodTailThunk_0122adf0()
{
    g_DefaultAllocator.CDefaultAllocator::~CDefaultAllocator();
}
