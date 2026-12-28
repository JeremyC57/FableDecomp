from sw import *
B=open(D+'src/00ac8c80.cpp').read(); vs=[('base',B)]
C='#include "stlport/fable_map.h"\n'
def lst(s): return s.replace(C,'#define FABLE_RETAIL_QUADRIC_CINDEXLIST_SIZE\n#define FABLE_RETAIL_QUADRIC_FACE_FOLD_PASS27\n#define FABLE_RETAIL_QUADRIC_ADJACENT_FACE_PASS32\n'+C).replace('std::set<unsigned long>& face_indices = vertex.FaceList.Indices','const CIndexList& face_indices = vertex.FaceList').replace('face_indices.size() != 0','!face_indices.Empty()').replace('face_indices.size()','face_indices.GetSize()').replace('face_indices.begin()','face_indices.Begin()').replace('face_indices.end()','face_indices.End()')
def at(s): return s.replace(C,'#define FABLE_RETAIL_CARRAY_ORIGINAL_AT_VECTOR_INDEX_PASS22\n'+C).replace('Faces[face_index]','Faces.At(face_index)')
def asr(s,n,w): return s.replace('#include "engine/CArray.h"\n','#define FABLE_RETAIL_ASSERT_DEAD_ARM\n#include "fable_assert.h"\n#include "engine/CArray.h"\n',1).replace(w,w+'__ASSERT__;\n'*n,1)
vs+=[('lst',lst(B)),('at',at(B)),('lst_at',at(lst(B)))]
def nz(s): return s.replace('NORMALISE_NAMED_SQUARED','NORMALISE_UNPAREN')
vs+=[('nz'+n,nz(s)) for n,s in vs[:4]]
sweep(vs)
