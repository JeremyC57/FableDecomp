exec(open('../x/ai.py').read().split("PE='enum")[0])
t=open('0079fe90.cpp',newline='').read().replace('\r\n','\n')
i=t.index('struct CLightningBeam {'); h,b=t[:i],t[i:]
b=b.replace('struct CLightningBeam {','class CTCWillLightning { public:\n    class CLightningBeam;\n};\nclass CTCWillLightning::CLightningBeam { public:',1).replace('void CLightningBeam::Deactivate','void CTCWillLightning::CLightningBeam::Deactivate').replace('for (CRetailList<CCountedPointer<CLightningBeam> >','for (CRetailList<CCountedPointer<CLightningBeam> >')
open('0079fe90.cpp','w',newline='').write(h+b)
t=open('007a0310.cpp',newline='').read().replace('\r\n','\n')
o='struct CLightningBeam {\n    long m_lsState;                              // +0x00 ELightningState\n    void Deactivate(CIntelligentPointer<CThingCreatureBase> player); // 0x0079FE90\n};\nclass CTCWillLightning { public:\n'
assert t.count(o)==1
t=t.replace(o,'class CTCWillLightning { public:\n    class CLightningBeam { public:\n        long m_lsState;                          // +0x00 ELightningState\n        void Deactivate(CIntelligentPointer<CThingCreatureBase> player); // 0x0079FE90\n    };\n')
open('007a0310.cpp','w',newline='').write(t)
