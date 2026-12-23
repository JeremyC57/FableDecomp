# vec1150.py: 0x008E1150 takes std::vector<C3DVector> (stlport/fable_containers.h) for its hand-written C3DVectorVector: gives the PDB name of the constructor and of vector::resize
import glob,re
p=glob.glob('rebuild/src/compiled/*/*/*_008e1150.cpp')[0]; s=open(p,encoding='utf-8',newline='').read(); assert '\r\n' not in s
i=s.index('extern "C" void __cdecl free(void* p);'); j=s.index('class CCardinalSpline { public:'); s=s[:i]+s[j:]
s=s.replace('    C3DVectorVector ControlPoints;         // +0x00','    std::vector<C3DVector> ControlPoints;  // +0x00')
s=s.replace('C3DVectorVector& points','std::vector<C3DVector>& points'); assert 'C3DVectorVector' not in s[s.index('#define'):],1
s=s.replace('#define FABLE_RETAIL_CCHARSTRING\n','#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY   // resize(n, value) 0x0075C040 is called\n#define FABLE_RETAIL_CCHARSTRING\n',1)
open(p,'w',encoding='utf-8',newline='').write(s)
