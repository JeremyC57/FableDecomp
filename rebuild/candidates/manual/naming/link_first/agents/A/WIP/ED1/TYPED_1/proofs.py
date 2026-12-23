"""proofs.py [OBJDIR] : DIFFCOPY_REF.tsv, DIFFCOPY_OK.txt and the Cures lines (harmless/) for the three clears"""
import os,json,subprocess,sys
K=os.environ['KEEP']+'/'; O=sys.argv[1] if len(sys.argv)>1 else os.environ['L']+'/hobj_E1_TYPED_1'; E={v[0][0]:(s,v[0][1]) for s,v in json.load(open(K+'CLEAR_1/emitters.json')).items()}
R=['home\trow\tsymbol\treason']; P=['Copies this kit adds that differ from their landed home and do the same (owner, 2026-12-23: harmless copies may stay). agents/B/state/emu_valid.py, --mem tree:8/1: --mut (ordered trees of 0 to 9 nodes); the deleting destructors without --mem.']; C=[]
for a in('006daec0','00801570','008015b0'):
    s,h=E[a]; x=subprocess.run([sys.executable,'tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/harmless_copy.py','hash',s,O+'/%s.new.obj'%a],capture_output=True,text=True).stdout.split()[-1]
    R.append('\t'.join((h,a,s,"the tree's clear, unused in this object, 51-byte form of the 41-byte home; does the same"))); up=lambda q:'0x'+q.upper()
    P.append('- home %s %s 41 bytes; copy in %s, 51 bytes, nothing in the object refers to it. Same behaviour: 60 runs, blocks run in home and copy 3/3 3/3, mistakes found 5 / 6. Copy sha1 %s. Not found, and why it changes nothing: +3 mov eax, dword ptr [esi + 4]: the test then reads the header pointer, which is never null, so an empty tree is cleared again to the values it has.'%(up(h),s,up(a),x))
    C.append("Cures tried for %s %s: force-inlining the tree's clear leaves the copy in the object (51 bytes, map::clear 51 bytes); declaring it without a body, or `extern template` for it, takes the copy away but turns map::clear into a 5-byte jump where retail has 51 bytes."%(up(a),up(h)))
G='??_G?$CIntelligentPointer@VCVillageTaskBase@@@@UAEPAXI@Z'
for a in '0093e870 0093edb0 0093fa90 009405a0 009407e0 00943aa0'.split():
    x=subprocess.run([sys.executable,'tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/harmless_copy.py','hash',G,O+'/%s.new.obj'%a],capture_output=True,text=True).stdout.split()[-1]
    R.append('\t'.join(('0065e3a3',a,G,'the deleting destructor in the class table this constructor stores, speed form (add esp,4) of the size-form home (pop ecx); does the same')))
    P.append('- home 0x0065E3A3 %s 28 bytes; copy in 0x%s, 30 bytes, named by the class table of the object. Same behaviour: 89 runs, blocks run in home and copy 3/3 3/3, mistakes found 4 / 4. Copy sha1 %s.'%(G,a.upper(),x))
    C.append('Cures tried for 0x%s 0x0065E3A3: `#pragma optimize("s", on)` behind the constructor makes the copy equal to its home, but the constructor is compiled for size too (section alignment 1, retail and HEAD 16); the pragma around the headers changes nothing (30 bytes): VC7.1 compiles template functions at the end of the file.'%a.upper())
d=K+'TYPED_1/harmless/'; w=lambda f,L:open(d+f,'w').write('\n'.join(L)+'\n'); w('DIFFCOPY_REF.tsv',R); w('DIFFCOPY_OK.txt',P); w('README.md',C); print(len(P)-1,'proofs')
