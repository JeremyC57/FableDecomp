"""the builder reads flags from the committed catalog: CompilerFlags lines of CATALOG_EDITS.tsv as a throwaway commit in the own clone (push address no_push); the kit carries them itself"""
import subprocess,sys
sys.path.insert(0,'tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit'); import catalog_edits as C
p='rebuild/build_candidates.ps1'; L=[r for r in C.rows('/opt/fable_lane/p9_b4/k_v5/CATALOG_EDITS.tsv') if r['field']=='CompilerFlags']; assert len(L)==15
raw=open(p,'rb').read(); bom=raw[:3]==b'\xef\xbb\xbf'; t=C.edit(raw.decode('utf-8-sig'),L); open(p,'wb').write(('\ufeff' if bom else '').encode()+t.encode('utf-8'))
assert subprocess.run(['git','remote','get-url','--push','origin'],capture_output=True,text=True).stdout.strip()=='no_push'
subprocess.run(['git','-c','user.name=b4','-c','user.email=b4@localhost','commit','-q','-m','THROWAWAY (never pushed): CompilerFlags of B_VECGROW_1','--',p],check=True)
