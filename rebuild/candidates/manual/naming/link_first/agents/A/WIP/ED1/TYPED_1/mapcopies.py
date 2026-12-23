"""mapcopies.py ROOT : two landed rows that carried a wrong copy of a CVectorMap member under the name its home gets in this kit: 0076c750 (Update's body named Sort), 00767da0 (Sort without clearing the flag)"""
import sys,os,subprocess
root=sys.argv[1]
def one(a,reps):
    f=subprocess.run(['git','ls-files','rebuild/src/compiled/*_%s.cpp'%a],capture_output=True,text=True).stdout.split()[0]; t=open(f,encoding='utf-8',newline='').read()
    for o,n in reps: assert t.count(o)==1,(a,o); t=t.replace(o,n)
    os.makedirs(os.path.dirname(root+'/'+f),exist_ok=True); open(root+'/'+f,'w',encoding='utf-8',newline='').write(t)
one('0076c750',(('    void Sort()\n','    void Update()                                     // 0x0076C360 / 0x0076C6B0, inline here\n'),('    VectorParams.Sort();\n    UpdateParams.Sort();\n','    VectorParams.Update();\n    UpdateParams.Update();\n'),("each map's inline Sort()","each map's inline Update()")))
one('00767da0',(('    void Sort() { std::sort(Data.begin(), Data.end(), Compare); }\n','    void Sort() { std::sort(Data.begin(), Data.end(), Compare); Dirty = false; }   // 0x0076C180 / 0x0076C380\n'),('    void Update() { if (Dirty) { Sort(); Dirty = false; } }\n','    void Update() { if (Dirty) Sort(); }                                           // 0x0076C360 / 0x0076C6B0\n')))
one('007f2dc0',(('#define FABLE_RETAIL_CVECTORMAP_INSERT\n','#define FABLE_RETAIL_STLP_SORT_FASTCALL   // std::sort is __fastcall in retail: the Update copies 0x0076C360 / 0x0076C6B0\n#define FABLE_RETAIL_CVECTORMAP_INSERT\n'),))
print('3 rows with corrected map members')
