// std::fill<CANavQuadTreeNode**,CANavQuadTreeNode*>(CANavQuadTreeNode** first, CANavQuadTreeNode** last, CANavQuadTreeNode* const& val) -- STLport fill: store val into every slot of [first, last)
// Leaf: ??$fill@PAPAVCANavQuadTreeNode@@PAV1@@std@@YIXPAPAVCANavQuadTreeNode@@0ABQAV1@@Z
// Name (agentNFB12 2026-12-08, run fillnav1; was the made-up ?fill_ENavigatorType@@YIXPAH0PBH@Z, an engine enum carried over a byte-identical body).
//   Retail has no ICF here: each fill copy is a separate address, so the instance is the one its only caller names. Callers
//   0x00A81924 and 0x00A8197E both sit in 0x00A81890 vector<CANavQuadTreeNode*>::_M_fill_insert (STLport calls fill(pos, ..., x_copy) with its own
//   element type); binder 0x00A7AF60 CNavQuadTree::LoadFromFile binds 0x00A81890 by that type, and Ego_r.pdb has vector<CANavQuadTreeNode*>.
//   FableWin.pdb has this spelling.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A7D010, `ret 4` (__fastcall: first in ecx, last in edx, the value reference on the stack).
// Shape: STLport 4.x `fill(first, last, const T& val) { for (; first != last; ++first) *first = val; }` (the 0x0050E500 form).
class CANavQuadTreeNode;

namespace std {

template <class ForwardIter, class T>
void __fastcall fill(ForwardIter first, ForwardIter last, const T& val)
{
    for (; first != last; ++first)
        *first = val;
}

template void __fastcall fill<CANavQuadTreeNode**, CANavQuadTreeNode*>(CANavQuadTreeNode** first, CANavQuadTreeNode** last, CANavQuadTreeNode* const& val);

}
