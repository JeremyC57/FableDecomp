// NDisplayView::CViewBase::OnUninit() -- the base view has nothing to tear down: empty
// Leaf: ?OnUninit@CViewBase@NDisplayView@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0069E830: `ret` (slot 0 of the RTTI vftables of NDisplayView::CViewBase 0x0125C7CC and of the
//   derived CView3DBase 0x0125C7E0 / CView3DThirdPerson 0x0125C7F8, which do not override it).
// Name evidence: FableWin.pdb 0x0220F2E0 (one PDB) ?OnUninit@CViewBase@NDisplayView@@UAEXXZ; retail symbol map tier P1 (vt, cdx).
//   Was the shared made-up stand-in `?Hook@T@@QAEXXZ` (31 definers: group-1 collision).
// Class: no shared header models NDisplayView::CViewBase (RTTI: no base class); a local declaration of the one virtual this row defines.
namespace NDisplayView {
class CViewBase {
public:
    virtual void OnUninit();
};
}

void NDisplayView::CViewBase::OnUninit()
{
}
