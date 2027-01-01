import os
S=os.environ['S']; f='rebuild/src/compiled/00/ac/QuadricOptimiserInternalsCOptimisedPrimitive_PaintSegment_00ac8170.cpp'
t=open('w/U3c1/rebuild/src/compiled/00/ac/QuadricOptimiserInternalsCOptimisedPrimitive_PaintSegments_00ac8540.cpp',encoding='latin1').read()
h=open(S+'/wt_ed2/'+f,encoding='latin1').read().replace('\r',''); h=h[:h.index('extern "C" void* __cdecl malloc')]; b=t[t.index('#define FABLE_RETAIL_STLP_LIST'):]
j=b.index('void COptimisedPrimitive::PaintSegment(unsigned long face'); q=b.index('void COptimisedPrimitive::PaintSegments()\n'); k=b.index('\n}\n}\n',q)+3; z='        if (start_face'
A='''void COptimisedPrimitive::PaintSegments()
{
    long no_faces = Faces.size();
    SegmentCount = 0;
    if (false) {} else for (long c_face = 0; c_face < no_faces; ++c_face) {
        COptimisedFace& start_face = Faces[c_face];
        if (start_face.Exists && start_face.Segment == -1) {
            std::list<long> output_faces;
            PaintSegment(c_face, SegmentCount, output_faces);
            SegmentCount++;
        }
    }
}
'''
L=('''    COptimisedFace* faces = &Faces[0];
    std::list<long> input_faces;
    faces[start_index].Segment = colour;
''','''    COptimisedFace& start_face = Faces[start_index];
    std::list<long> input_faces;
    start_face.Segment = colour;
''')
for o in (0,1):
  P1='''void COptimisedPrimitive::PaintSegment(unsigned long start_index, long colour, std::list<long>& output_faces)
{
'''+L[o]+'''    input_faces.push_back(start_index);
    while (!input_faces.empty()) {
        long face_index = input_faces.front();
        input_faces.pop_front();
        output_faces.push_back(face_index);
        COptimisedFace& face = Faces[face_index];
        for (long c_edge = 0; c_edge < 3; ++c_edge) {
            long edge = face.Edges[c_edge];
            if (edge != -1 && Faces[edge].Exists && Faces[edge].Segment == -1) {
                Faces[edge].Segment = colour;
                input_faces.push_back(edge);
            }
        }
    }
}
'''
  x=b[:j]+A+'\n'+P1+b[k:]; x=x.replace('long face, long segment, std::list<long>& faces);','long start_index, long colour, std::list<long>& output_faces);')
  d='w/U3z%d/'%o; os.makedirs(os.path.dirname(d+f),exist_ok=True); open(d+f,'w',newline='').write(h+x); open(d+'rows','w').write('00ac8170\n')
