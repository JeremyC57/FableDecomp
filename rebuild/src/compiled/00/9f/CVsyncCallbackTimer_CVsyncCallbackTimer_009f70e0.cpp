// CVsyncCallbackTimer::CVsyncCallbackTimer() -- construct the vsync timer: build the empty FreeQueoryObjects and PendingQueories query lists, zero the shared CPU/GPU frame stamps, PendingFrame = 1, FinishedFrame = 0
// Leaf: ??0CVsyncCallbackTimer@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009F70E0, 354 bytes, thiscall, returns this. Caller: 0x009C0EC8 (`new` 0x14 bytes,
//   stored at +0x294 of the display device owner). The chunk label "Init_ListHeads" is descriptive.
// Layout (Ego_r.pdb CVsyncCallbackTimer, retail 0x14 with STLport's 4-byte list): Device +0 (left alone), FreeQueoryObjects +4,
//   PendingQueories +8 (list<CPendingQuery>, 0x18-byte nodes), PendingFrame +0xC, FinishedFrame +0x10.
// Globals (C32X k1 respell, 2026-12-12): the five private statics of CVsyncCallbackTimer, named in both PDBs (S_PUB32 +
//   LF_STMEMBER): GPUBlocks 0x013CB4B0 (volatile CGPUInfoBlock[2]: GPUTimeStamp, GPUPrevTimeStamp, GPUFrameCount, Locked),
//   CPUTimeStamp 0x013CB4E0, CPUPrevTimeStamp 0x013CB4E8, CPUFrameCount 0x013CB4F0, LatestBlockIndex 0x013CB4F4. They replace the
//   descriptive g_CPUFrameStamps / g_GPU* / g_CurrentCPUFrameStamp (which had CPU and GPU swapped against the PDB members), so the
//   ctor, GetInfo 0x009F7050 and the Codex row OnPostSwapScreens 0x009F73C0 share one name per address. The class keeps its local
//   model: the shared engine/CVsyncCallbackTimer.h + stlport/fable_containers.h list does not inline its constructor under /Od
//   (168 B with out-of-line list ctors against retail's 354 B), so only the statics (the header's spelling) are added here.
// Callees: 0x00BFEA0E malloc (STLport allocate(1) through __malloc_alloc::allocate, not folded: its __result local is
//   the extra frame temporary).
// Shape: an UNOPTIMISED TU (`#pragma optimize("", off)`, as the whole 0x009F7020..0x009F7ECx timer TU): `this` spilled to
//   [ebp-0x28], the inlined list constructors keep their `this`, malloc and ternary temporaries in frame slots, stores in
//   source order with every 0.0 loaded from the double pool 0x0122ED70.
#pragma optimize("", off)
extern "C" void* __cdecl malloc(unsigned int size);                 // 0x00BFEA0E

namespace std {

class __malloc_alloc {
public:
    static void* allocate(unsigned int __n)
    {
        void* __result = malloc(__n);
        return __result;
    }
};

template <class _Tp> class allocator {
public:
    allocator() {}
    _Tp* allocate(unsigned int __n) { return __n != 0 ? (_Tp*)__malloc_alloc::allocate(__n * sizeof(_Tp)) : 0; }
};

template <class _Value, class _Tp, class _MaybeReboundAlloc>
class _STLP_alloc_proxy : public _MaybeReboundAlloc {
public:
    _Value _M_data;
    _STLP_alloc_proxy(const _MaybeReboundAlloc& __a, _Value __p) : _MaybeReboundAlloc(__a), _M_data(__p) {}
};

struct _List_node_base {
    _List_node_base* _M_next;
    _List_node_base* _M_prev;
};

template <class _Tp> struct _List_node : public _List_node_base {
    _Tp _M_data;
};

template <class _Tp, class _Alloc>
class _List_base {
public:
    typedef _List_node<_Tp> _Node;
    _List_base(const _Alloc&) : _M_node(allocator<_Node>(), (_Node*)0)
    {
        _Node* __n = _M_node.allocate(1);
        __n->_M_next = __n;
        __n->_M_prev = __n;
        _M_node._M_data = __n;
    }
    _STLP_alloc_proxy<_Node*, _Node, allocator<_Node> > _M_node;
};

template <class _Tp, class _Alloc = allocator<_Tp> >
class list : public _List_base<_Tp, _Alloc> {
public:
    explicit list(const _Alloc& __a = _Alloc()) : _List_base<_Tp, _Alloc>(__a) {}
};

}

struct IDirect3DDevice9;
struct IDirect3DQuery9;

class CVsyncCallbackTimer {
public:
    struct CPendingQuery {                          // 0x10 bytes
        IDirect3DQuery9* Query;                     // +0x00
        long Frame;                                 // +0x04
        double TimeStamp;                           // +0x08
    };

    CVsyncCallbackTimer();

    IDirect3DDevice9* Device;                       // +0x00
    std::list<CPendingQuery> FreeQueoryObjects;     // +0x04
    std::list<CPendingQuery> PendingQueories;       // +0x08
    long PendingFrame;                              // +0x0C
    long FinishedFrame;                             // +0x10

private:
    struct CGPUInfoBlock {                          // 0x18 bytes (Ego_r / FableWin)
        double GPUTimeStamp;                        // +0x00
        double GPUPrevTimeStamp;                    // +0x08
        long GPUFrameCount;                         // +0x10
        long Locked;                                // +0x14 (the InterlockedIncrement/Decrement count of GetInfo 0x009F7050)
    };
    static volatile CGPUInfoBlock GPUBlocks[2];     // 0x013CB4B0
    static volatile long LatestBlockIndex;          // 0x013CB4F4
    static double CPUTimeStamp;                     // 0x013CB4E0
    static double CPUPrevTimeStamp;                 // 0x013CB4E8
    static long CPUFrameCount;                      // 0x013CB4F0
};

CVsyncCallbackTimer::CVsyncCallbackTimer()
{
    CPUFrameCount = 0;
    LatestBlockIndex = 0;
    GPUBlocks[0].GPUTimeStamp = 0.0;
    GPUBlocks[0].GPUPrevTimeStamp = 0.0;
    GPUBlocks[1].GPUTimeStamp = 0.0;
    GPUBlocks[1].GPUPrevTimeStamp = 0.0;
    CPUTimeStamp = 0.0;
    CPUPrevTimeStamp = 0.0;
    GPUBlocks[0].GPUFrameCount = 0;
    GPUBlocks[0].Locked = 0;
    GPUBlocks[1].GPUFrameCount = 0;
    GPUBlocks[1].Locked = 0;
    PendingFrame = 1;
    FinishedFrame = 0;
}
