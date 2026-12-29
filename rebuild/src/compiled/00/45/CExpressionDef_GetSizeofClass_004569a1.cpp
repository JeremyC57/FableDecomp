// Leaf: ?GetSizeofClass@CExpressionDef@@UAEKXZ
// Size mode: 0x004569A1 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
class CExpressionDef { public:
    virtual unsigned long GetSizeofClass();
};
unsigned long CExpressionDef::GetSizeofClass()
{
    return 0x90;
}
// Flatten route (flatten_pilot v4, NF324): CExpressionDef_GetSizeofClass -> CExpressionDef::GetSizeofClass, the RTTI-placed PDB member; class model: the row's local class model.
