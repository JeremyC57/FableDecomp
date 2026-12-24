"""ip_rows2.py: on C5's row texts: the destructors as retail's ??_G copies need them"""
import glob
def ed(a,*R):
    f=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]; t=open(f,newline='').read()
    for o,n in R:
        if n in t: continue
        assert t.count(o)==1,(a,o,t.count(o)); t=t.replace(o,n)
    open(f,'w',newline='').write(t)
ed('00bc5b70',('struct CEngineInternalPrimitiveChanger : CEngineInternalPrimitiveBase {   // vtable 0x012A662C; 0x64 bytes\n','struct CEngineInternalPrimitiveChanger : CEngineInternalPrimitiveBase {   // vtable 0x012A662C; 0x64 bytes\n    virtual ~CEngineInternalPrimitiveChanger();    // 0x00BC5F50\n'))
ed('00bca8b0',('class CEngineInternalPrimitiveSpriteTrail : public CEngineInternalPrimitiveBase { public:   // vtable 0x012A6A4C; 0xb4 bytes\n','class CEngineInternalPrimitiveSpriteTrail : public CEngineInternalPrimitiveBase { public:   // vtable 0x012A6A4C; 0xb4 bytes\n    virtual ~CEngineInternalPrimitiveSpriteTrail();   // 0x00BCC340\n'))
ed('00bcd600',('class CEngineInternalPrimitiveWeaponTrail : public CEngineInternalPrimitiveBase { public:   // vtable 0x012A6B24; 0x7c bytes\n','class CEngineInternalPrimitiveWeaponTrail : public CEngineInternalPrimitiveBase { public:   // vtable 0x012A6B24; 0x7c bytes\n    virtual ~CEngineInternalPrimitiveWeaponTrail();   // 0x00BCDE40\n'))
ed('00bc68b0',('    CWideString();                                 // 0x0099AED0\n','    CWideString();                                 // 0x0099AED0\n    ~CWideString();                                // 0x0099B510\n'))
ed('00be21f0',('''struct CHandleArray {                              // CArray<CEnginePrimitiveHandle>, retail 12 bytes
    CEnginePrimitiveHandle* m_pFirst;
    CEnginePrimitiveHandle* m_pLast;
    CEnginePrimitiveHandle* m_pEnd;
    CHandleArray() : m_pFirst(0), m_pLast(0), m_pEnd(0) { }
};
''','''template<class T> class CArray { public:           // retail: 12 bytes (an STLport vector)
    T* m_pFirst;
    T* m_pLast;
    T* m_pEnd;
    CArray() : m_pFirst(0), m_pLast(0), m_pEnd(0) { }
    ~CArray();                                     // 0x00AF7210 for CEnginePrimitiveHandle
};
'''),('    CHandleArray     Primitives;                   // +0x94','    CArray<CEnginePrimitiveHandle> Primitives;     // +0x94'))
