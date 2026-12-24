import sys
U,form=sys.argv[1:]; s=open(U).read(); i=s.index('inline NShape::CShape::~CShape()\n{\n}\n')+len('inline NShape::CShape::~CShape()\n{\n}\n'); j=s.index('// Fidelity: FableWin and Ego_d agree')
t={'a':'inline NShape::CClosedShapeBase::~CClosedShapeBase()\n{\n}\ninline NShape::CSubdivisionTriangle::~CSubdivisionTriangle()\n{\n}\n','b':'inline NShape::CClosedShapeBase::~CClosedShapeBase()\n{\n}\nFABLE_FORCEINLINE NShape::CSubdivisionTriangle::~CSubdivisionTriangle()\n{\n}\n','c':'FABLE_FORCEINLINE NShape::CClosedShapeBase::~CClosedShapeBase()\n{\n}\ninline NShape::CSubdivisionTriangle::~CSubdivisionTriangle()\n{\n}\n'}[form]
open(U,'w').write(s[:i]+t+s[j:])
