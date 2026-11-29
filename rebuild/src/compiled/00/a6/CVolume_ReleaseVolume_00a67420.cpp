struct VolObj;
typedef void (__stdcall *VolFn)(VolObj*);

struct VolVtbl
{
    VolFn f0;
    VolFn f1;
    VolFn release;
};

struct VolObj
{
    VolVtbl* vtbl;
};

class CVolume
{ public:
    int pad0;
    VolObj* m_vol;
protected:
    void ReleaseVolume();
};

void CVolume::ReleaseVolume()
{
    VolObj* v = m_vol;
    if (v)
    {
        v->vtbl->release(v);
        m_vol = 0;
    }
}
// Naming (NF494, 2026-11-29): self ?ReleaseVolume@CVolume@@QAEXXZ -> ?ReleaseVolume@CVolume@@IAEXXZ (protected in both PDB sets; NF492: bracket Unlock .. Swizzle, extent IN lib_volume).
