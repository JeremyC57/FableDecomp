// CMeshDataBank::ProcessLoadingQueue(void* context, double time) -- run the three loading queues embedded at +0x170, +0x2e4 and +0x268 (0x009FC410 with (context, time) each)
// Name fix (PLAN3 S2_SIG1), signature on the existing model; bytes unchanged:
//   the self: ?ProcessLoadingQueue@CMeshDataBank@@QAEXPAXN@Z -> ?ProcessLoadingQueue@CMeshDataBank@@QAEX_NN@Z (Ego_r + FableWin)
//   the call to 0x009FC410: ?Process@CLoadingQueue_00a23b00@@QAEXPAXN@Z -> ?Process@CLoadingQueue_00a23b00@@QAEX_NN@Z (stand-in class, PDB letters)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A23B00, length 80 bytes.
// Leaf: ?ProcessLoadingQueue@CMeshDataBank@@QAEX_NN@Z
// Callees: 0x009FC410 (thiscall on each queue; the manifest label `_Cons_val<...>` is propagated). Shape: the context in edi, the double re-pushed through the FPU for each call, `ret 0Ch`.
struct CLoadingQueue_00a23b00 {
    unsigned char m_body[4];
    void Process(bool flag, double time);          // 0x009FC410
};

class CMeshDataBank { public:
    unsigned char          _pad00[0x170];
    CLoadingQueue_00a23b00 m_queueA;               // +0x170
    unsigned char          _pad174[0xf4];
    CLoadingQueue_00a23b00 m_queueC;               // +0x268
    unsigned char          _pad26c[0x78];
    CLoadingQueue_00a23b00 m_queueB;               // +0x2e4
    void ProcessLoadingQueue(bool flag, double time);
};

void CMeshDataBank::ProcessLoadingQueue(bool flag, double time)
{
    m_queueA.Process(flag, time);
    m_queueB.Process(flag, time);
    m_queueC.Process(flag, time);
}