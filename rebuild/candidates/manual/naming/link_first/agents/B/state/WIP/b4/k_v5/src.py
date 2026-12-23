"""k_v5/s4 + comments -> k10/src, tests -> k10/tst, flags -> k10/flags.tsv"""
import re,shutil,os
B='/opt/fable_lane/p9_b4/'; ow='grow the block to size + max(size, n) and put the head, n copies of x and (unless atEnd) the tail into it'
fi='insert n copies of x at position: slide the tail inside the spare room, or grow through _M_insert_overflow'
al='allocate n elements (none for zero), copy-construct [first, last) into them, return the block'
R={ # what, retail, identity, callees, form
'0046eb9e':(al,'70 bytes, thiscall `ret 0Ch`; size TU.','its one caller is vector<C2DVector>::operator= 0x0046EABD, which CPlayerGuiDef::operator= 0x0046CE2D calls for the three vector<C2DVector> members Ego_r.pdb gives that class.','malloc 0x00BFEA0E.'),
'00470bf0':(ow,'232 bytes, thiscall `ret 14h`; size TU with a frame pointer.','its one caller is _M_fill_insert 0x00470A9C of the same vector, landed under that name.','malloc 0x00BFEA0E, free 0x00BFEA14.'),
'004edd13':(ow,'230 bytes, thiscall `ret 14h`; size TU with a frame pointer.','its one caller is 0x004EDC8F in _M_fill_insert 0x004EDB3E of the same vector; stride 0x30 = CPrizeScoreDef (Ego_r.pdb).','malloc 0x00BFEA0E, std::_Construct<CPrizeScoreDef, CPrizeScoreDef> 0x004EAC30 and _M_clear 0x004EABC2, both out of line.'),
'0052a960':(ow,'259 bytes, thiscall `ret 14h`.','its one caller is _M_fill_insert 0x0052B150 of vector<ThingLList>, the type of CThingManager::UpdateLists (Ego_r.pdb).','malloc 0x00BFEA0E, free 0x00BFEA14.'),
'00674030':(al,'86 bytes, thiscall `ret 0Ch`.','its one caller is operator= 0x00674400 of the entry vector of CExpressionSet::Expressions, a CVectorMap<EExpressionType, CExpressionSet::CEntry> (Ego_r.pdb); 12-byte elements.','malloc 0x00BFEA0E.'),
'00710980':(ow,'209 bytes, thiscall `ret 14h`.','2-byte elements; CAnimSet::AddAnim 0x0070D2F0 appends to CAnimSet::Anims, a vector<short>, with it.','malloc 0x00BFEA0E, free 0x00BFEA14, memmove 0x00BFEAE6.'),
'00755350':(ow,'259 bytes, thiscall `ret 14h`.','called by CTCLook::UpdateTurningAnims 0x00754050 for its table of turning animations.','malloc 0x00BFEA0E, free 0x00BFEA14.'),
'0081c160':(ow,'259 bytes, thiscall `ret 14h`.','its one caller is _M_fill_insert 0x0081CF90 of vector<CSkeletalMorphs::CEntry>, which resize 0x0081DF50 (FableWin.pdb) calls.','malloc 0x00BFEA0E, free 0x00BFEA14.'),
'009e3330':(ow,'216 bytes, thiscall `ret 14h`.','its one caller is _M_fill_insert 0x009E3430 of vector<CVertexBufferWin32*>, the type of CFontManager::VertexBuffers (Ego_r.pdb).','malloc 0x00BFEA0E, free 0x00BFEA14, memmove 0x00BFEAE6.'),
'00ae5a30':(al,'thiscall `ret 0Ch`.','its one caller is operator= 0x00AE6690 of vector<C3DVertexBlend2>, the vertex blends of C3DGroup2 (Ego_r.pdb).','malloc 0x00BFEA0E.'),
'00ae6a70':(ow,'259 bytes, thiscall `ret 14h`.','called from _M_fill_insert 0x00AE6E60 of vector<C3DQuad2>, which resize 0x00AE7AA0 (FableWin.pdb) calls.','malloc 0x00BFEA0E, free 0x00BFEA14.'),
'00b43e10':(ow,'216 bytes, thiscall `ret 14h`.','its one caller is _M_fill_insert 0x00B43F80 of vector<CEngineMap*>, the type of CEngineWorldMap::MapList (Ego_r.pdb).','malloc 0x00BFEA0E, free 0x00BFEA14, memmove 0x00BFEAE6.'),
'00411db0':(fi,'339 bytes, thiscall `ret 0Ch`.','28-byte elements; called by resize 0x004129F0 of vector<CActionInputControl>, landed under that name.','__uninitialized_copy 0x0040FF80, __copy_backward 0x0040EB60, fill 0x0040E9A0, __uninitialized_fill_n 0x0040EAC0, _M_insert_overflow 0x004117C0.'),
'0047c140':(ow,'270 bytes, thiscall `ret 14h`.','called by CHeroLogBook::AddLogEntry 0x0047AD46 and 0x0047ADD6 and by push_back 0x0047C4C0 of the same vector; three CWideString (Ego_r.pdb).','malloc 0x00BFEA0E, free 0x00BFEA14, CWideString copy constructor 0x0099B720, __uninitialized_copy 0x0047B670, __uninitialized_fill_n 0x0047B6C0, __destroy_aux 0x0047BAF0.'),
'0052b9d0':(fi,'333 bytes, thiscall `ret 0Ch`.','called by resize 0x0052BEA0 of vector<CThingTypeInfo>, the vector at +0x3C of CThingManager (Ego_r.pdb).','CCharString copy constructor 0x0099EC30 and destructor 0x0099EAE0, __uninitialized_copy 0x00527BB0, __copy_backward 0x00526FE0, __uninitialized_fill_n 0x00526E40, fill 0x00527C10, _M_insert_overflow 0x0052B3D0.'),
'00720f40':(ow,'270 bytes, thiscall `ret 14h`.','called by AddMorph 0x0071CF70 and by push_back 0x007216F0 of the same vector; 12-byte elements.','malloc 0x00BFEA0E, free 0x00BFEA14, __uninitialized_copy 0x0071F180 (the tail).'),
'00759290':(fi,'294 bytes, thiscall `ret 0Ch`.','reached from insert 0x00759520 and from 0x00759648 of the entry vector of a CVectorMap<EBodyLocation, CWoundMorphs::CEntry> (Ego_r.pdb); 44-byte elements.','__uninitialized_copy 0x007586E0, __copy_backward_ptrs 0x007587A0, fill 0x00758220, uninitialized_fill_n 0x007587E0, _M_insert_overflow 0x00759190.'),
'008f6bb0':(ow,'thiscall `ret 14h`.','called by _M_fill_insert 0x008F6C90 of the same vector; 12-byte cells.','malloc 0x00BFEA0E, free 0x00BFEA14, __uninitialized_copy 0x008F6800, __uninitialized_fill_n 0x008F6860.'),
'0098d240':(ow,'thiscall `ret 14h`.','called by push_back 0x0098D820 of the same vector, which SetPixelShaderConstant 0x0098B390 uses; 16-byte elements.','malloc 0x00BFEA0E, free 0x00BFEA14, __uninitialized_copy 0x0098BF70, __uninitialized_fill_n 0x0098BFB0.'),
}
CI='called only by _M_insert_overflow 0x004117C0 and _M_fill_insert 0x00411DB0 of vector<CActionInputControl>%s; 28-byte elements.'
TI='called only by _M_insert_overflow 0x0052B3D0 and _M_fill_insert 0x0052B9D0 of vector<CThingTypeInfo>%s.'
R.update({
'0040ff80':('copy-construct [first, last) into raw storage at result, return the end','74 bytes, __fastcall `ret 8`.',CI%'','none.'),
'0040eac0':('copy-construct n copies of x into raw storage at first, return the end','70 bytes, __fastcall `ret 8`.',CI%', and at 0x0040FFFA in the stub beside them','none.'),
'0040e9a0':('assign x to every element of [first, last)','40 bytes, __fastcall `ret 4`.','called only by _M_fill_insert 0x00411DB0 of vector<CActionInputControl>, twice; 28-byte elements.','none.'),
'004117c0':(ow,'241 bytes, thiscall `ret 14h`.','its one caller is _M_fill_insert 0x00411DB0 of vector<CActionInputControl>, which resize 0x004129F0 calls; 28-byte elements.','malloc 0x00BFEA0E, free 0x00BFEA14, __uninitialized_copy 0x0040FF80, __uninitialized_fill_n 0x0040EAC0.'),
'00527bb0':('copy-construct [first, last) into raw storage at result, return the end','60 bytes, __fastcall `ret 8`.',TI%'','CCharString copy constructor 0x0099EC30.'),
'00526e40':('copy-construct n copies of x into raw storage at first, return the end','56 bytes, __fastcall `ret 8`.',TI%', and at 0x00527C5A in the stub beside them','CCharString copy constructor 0x0099EC30.'),
'00526fe0':('copy [first, last) from the back so that it ends at result, return the start','81 bytes, __fastcall `ret 0Ch`.','called only by _M_fill_insert 0x0052B9D0 of vector<CThingTypeInfo> and at 0x00527BFC in the stub beside it.','CCharString::operator= 0x0099EFB0.'),
'00527c10':('assign x to every element of [first, last)','52 bytes, __fastcall `ret 4`.','its one caller is _M_fill_insert 0x0052B9D0 of vector<CThingTypeInfo>.','CCharString::operator= 0x0099EFB0.'),
'00758220':('assign x to every element of [first, last)','40 bytes, __fastcall `ret 4`.','called only by _M_fill_insert 0x00759290, twice; 44-byte elements.','none.'),
})
HG={'0052a960','0040ff80'}   # /Gr at HEAD already
if __name__=='__main__':
    F={l.split('\t')[0]:l for l in open(B+'k10/flags.tsv')}
    for a in open(B+'k_v5/ROWS28').read().split():
        w,ret,idn,cal=R[a]; L=open(B+('k_v5/s4/%s.cpp' if os.path.exists(B+'k_v5/s4/%s.cpp'%a) else 'x/v4/h_%s.cpp')%a).read().rstrip('\n').split('\n'); leaf=L[0]; gr='// Flags: /Gr' in L or a in HG; L=[x for x in L[1:] if not x.startswith('// Flags')]
        inst=L[-1]
        if '_M_' not in inst:
            m=re.match(r'template .*?std::(\w+)<(.*?) \*,',inst); fn=m[1]; T=m[2]; args={'fill':'first, last, x','__uninitialized_copy':'first, last, result, tag','__uninitialized_fill_n':'first, n, x, tag','__copy_backward':'first, last, result, tag, distance'}[fn]
            hn=re.search(r'"(.*)"',[l for l in L if '"engine/' in l][-1])[1]; f={'fill':'_algobase.h','__copy_backward':'_algobase.h'}.get(fn,'_uninitialized.h')
            C=['// std::%s(%s) on %s -- STLport 4.6 %s: %s'%(fn,args,T,f,w),leaf,'// Flags: /Gr','// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, %s'%(a.upper(),ret),'// Identity (proven): '+idn,'// Callees: '+cal,'// Form: explicit instantiation of the template of stlport/fable_containers.h on the element of %s; it had an element class of its own.'%hn]
            open(B+'k10/src/%s.cpp'%a,'w').write('\n'.join(C+L)+'\n'); shutil.copy(B+'k_v5/tst/%s.cpp'%a,B+'k10/tst/%s.cpp'%a); F[a]='%s\t/O2 /Oy /W3 /Gr\n'%a; continue
        v=re.search(r'(std::vector<.*?), std::allocator<.*?::(_M_\w+)[<(]',inst); T=v[1]; T+=' >' if T.endswith('>') else '>'; fn=v[2]
        args={'_M_insert_overflow':'position, x, tag, n, atEnd','_M_fill_insert':'position, n, x','_M_allocate_and_copy':'n, first, last'}[fn]
        hd=[l for l in L if '"engine/' in l]; hn=re.search(r'"(.*)"',hd[-1])[1] if hd else None
        C=['// %s::%s(%s) -- STLport 4.6 _vector.%s: %s'%(T,fn,args,'h' if 'allocate' in fn else 'c',w),leaf]+(['// Flags: /Gr'] if gr else [])+['// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, %s'%(a.upper(),ret),'// Identity (proven): '+idn,'// Callees: '+cal,'// Form: explicit instantiation of the member of stlport/fable_containers.h'+(' on the element of %s'%hn if hn else '')+'; it had a vector of its own.']
        open(B+'k10/src/%s.cpp'%a,'w').write('\n'.join(C+L)+'\n'); shutil.copy(B+'k_v5/tst/%s.cpp'%a,B+'k10/tst/%s.cpp'%a); F[a]='%s\t/O2 /Oy /W3%s\n'%(a,' /Gr' if gr else '')
    open(B+'k10/flags.tsv','w').write(''.join(F.values()))
