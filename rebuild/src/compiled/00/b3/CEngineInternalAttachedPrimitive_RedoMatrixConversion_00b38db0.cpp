// CEngineInternalAttachedPrimitive::UndoMatrixConversion(CMatrix3x4& matrix) const -- rescale a 3x4 matrix in place: the third row (elements 6..8) by 100.0f, the first two rows (elements 0..5) by -100.0f
// Leaf: ?UndoMatrixConversion@CEngineInternalAttachedPrimitive@@QBEXAAVCMatrix3x4@@@Z
// Naming (NF536, 2026-11-30): Ego_r.pdb / FableWin.pdb ?UndoMatrixConversion@CEngineInternalAttachedPrimitive@@QBEXAAVCMatrix3x4@@@Z, the spelling the
//   landed 0x00B396E0 binds here; engine/CEngineInternalAttachedPrimitive.h declares `void UndoMatrixConversion(CMatrix3x4&)const;` (NF533-1 / NF533-4:
//   the header's declaration mangles to the new self, so the row-local model is respelled, as the landed twin 0x00B38E30
//   ?RedoMatrixConversion@...@@QBEXAAVCMatrix3x4@@@Z, which applies the inverse factors). The x100 / -x100 factors undo Redo's 0.01 / -0.01.
//   Was self ?RedoMatrixConversion@CEngineInternalAttachedPrimitive@@QAEXPAVCMatrix3x4@@@Z (the twin's name, a pointer, non-const).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B38DB0, length 113 bytes (+ int3 padding).
// Callees: none. Float pool: 0x01230A08 = 100.0f, 0x01275E8C = -100.0f.
// Shape: `this` is never read (thiscall member, `ret 4`); every element is `fld [m+i] ; fmul [pool] ; fstp [m+i]`
// -- an in-place `m[i] *= literal` (a literal multiplier is loaded after the operand). The third row is
// rescaled before the first two, which fixes the source statement order. The twin at 0x00B38E30 applies the
// inverse factors (0.01f / -0.01f). No PDB layout for the attached primitive is needed (`this` unused);
// the matrix is modelled as twelve floats.
class CMatrix3x4 { public:
    float m_elements[12];
};

class CEngineInternalAttachedPrimitive { public:
    void UndoMatrixConversion(CMatrix3x4& matrix) const;
};

void CEngineInternalAttachedPrimitive::UndoMatrixConversion(CMatrix3x4& matrix) const
{
    matrix.m_elements[6] *= 100.0f;
    matrix.m_elements[7] *= 100.0f;
    matrix.m_elements[8] *= 100.0f;
    matrix.m_elements[0] *= -100.0f;
    matrix.m_elements[1] *= -100.0f;
    matrix.m_elements[2] *= -100.0f;
    matrix.m_elements[3] *= -100.0f;
    matrix.m_elements[4] *= -100.0f;
    matrix.m_elements[5] *= -100.0f;
}