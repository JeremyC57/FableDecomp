"""headers of E4_STATICS_2, behind new switches"""
import sys,os; sys.path.insert(0,os.environ['L']+'/tools'); from edlib import *
def ins(h,anchor,txt,after=True):
    if len(sys.argv)>1 and h not in sys.argv[1:]: return
    p='rebuild/include/engine/'+h; t,n=rd(p); assert t.count(anchor)>=1,(h,anchor)
    if txt.split('\n')[0] in t: return
    i=t.index(anchor); i=i+len(anchor) if after else i; wr(p,t[:i]+txt+t[i:],n)
ins('CAFile.h','class CAFile : public CBaseClassNonCopyable {\n#endif\n','''#ifdef FABLE_RETAIL_CAFILE_DEBUGREADONLYDRIVES
    // Opt-in (kit E4_STATICS_2, rows 0x01223D40 0x0122A4F0): Ego_r.pdb and FableWin.pdb `dynamic initializer for 'CAFile::DebugReadOnlyDrives'', the
    // private static set<char> that ?SetDebugUseReadOnlyDrives@CAFile@@SIXPBV?$set@DU?$less@D@std@@V?$allocator@D@2@@std@@@Z copies to.
private:
    static std::set<char> DebugReadOnlyDrives;                             // 0x013BCA04
#endif
''')
if 0: ins('CTexture.h','class CTexture {\n','''#ifdef FABLE_RETAIL_CTEXTURE_BLANKTEXTURE
    // Opt-in (kit E4_STATICS_2, rows 0x01224290 0x0122AA00): ?BlankTexture@CTexture@@0V?$CCountedPointer@VCTexture@@@@A (Ego_d.pdb; Ego_r.pdb and
    // FableWin.pdb have its dynamic initializer in lib_texture.obj). Private; the includer includes engine/CCountedPointer.h first.
    static CCountedPointer<CTexture> BlankTexture;                         // 0x013CB4FC
#endif
''')
ins('CCRCSymbolMap.h','class CCRCSymbolMap : public CBaseClassNonCopyable {\npublic:\n','''#ifdef FABLE_RETAIL_CCRCSYMBOLMAP_CTOR
    // Opt-in (kit E4_STATICS_2, rows 0x0121A630 0x01228DD0): ??0CCRCSymbolMap@@QAE@XZ and ??1CCRCSymbolMap@@UAE@XZ (Ego_r.pdb / FableWin.pdb), out of line.
    CCRCSymbolMap();                                                       // 0x00A38500
    virtual ~CCRCSymbolMap();                                              // 0x004D1D50
#endif
''')
