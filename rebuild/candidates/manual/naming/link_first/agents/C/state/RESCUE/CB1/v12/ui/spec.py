"""spec.py CLASS ROW...: ~CCountedPointer<NUISystem::CLASS> and ReleaseData specialized in the size state (their homes are size-shaped), in src/ROW.cpp"""
import os,sys
D=os.environ['L']+'/v12/ui/'; t=sys.argv[1]; H={'CAction':('0x00429B72','0x00429160'),'CComponent':('0x00429C53','0x004291DE')}[t]
b='''// Scaffolding: the shared texts of ~CCountedPointer and ReleaseData, specialized only to give their copies in this object the size shape they have in Fable.exe
// (%s, %s). The state at the end of a file holds for all template members alike, and the others here are in the speed state.
#pragma optimize("s", on)
template <> inline void CCountedPointer<NUISystem::%s>::ReleaseData()
{
    if (Info) {
        --Info->RefCount;
        if (Info->RefCount == 0) {
            Info->DeleteFunc(Info->Data);
            delete Info;
        }
    }
    Data = 0;
    Info = 0;
}
template <> inline CCountedPointer<NUISystem::%s>::~CCountedPointer()
{
    ReleaseData();
}
#pragma optimize("", on)
'''%(H+(t,t))
X='#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA\n'
for a in sys.argv[2:]:
    s=open(D+'src/%s.cpp'%a,encoding='latin-1').read().replace('#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY\n','')
    i=s.index('#define FABLE_RETAIL'); s=s[:i]+X+s[i:]; k='\nnamespace NUISystem {\n'; assert s.count(k)==1,a
    open(D+'try/r3_%s.cpp'%a,'w',encoding='latin-1').write(s.replace(k,'\n'+b+k[1:],1))
