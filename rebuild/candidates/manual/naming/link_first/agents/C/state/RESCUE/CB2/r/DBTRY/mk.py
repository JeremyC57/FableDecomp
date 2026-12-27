import subprocess,re
S='/tmp/claude-0/s/912842151751/scratchpad/'; G=S+'wt_cb2_h'
f=[x for x in subprocess.run(['git','-C',G,'ls-files','rebuild/src/compiled'],capture_output=True,text=True).stdout.split() if x.endswith('_0064ae80.cpp')][0]
a=subprocess.run(['git','-C',G,'show','HEAD:'+f],capture_output=True,text=True).stdout
b=open(S+'lanes/CB2/r/C_PGUIDEF_1/e/00651b04.cpp').read()
fn=a[a.index('void NPlayerGui::CDrawAbilityButtons::DrawAbilityButton('):].rstrip().replace('NPlayerGui::CDrawAbilityButtons::DrawAbilityButton','CDrawAbilityButtons::DrawAbilityButton').replace('PlayerGui.','PlayerGui->')
d="    void DrawEffects(long index, const C2DVector& position, const CHeroAbilityDef& ability_def);        // 0x006451DD\n"; assert b.count(d)==1
b=b.replace(d,d+"    void DrawAbilityButton(const CEnginePrimitivePrepareInfo& info, std::vector<CDefPointer<const CHeroAbilityDef> >& ability_defs, long button_index,\n                           long ability_index, long level_offset, float alpha);                       // 0x0064AE80\n")
i=b.rindex('}'); b=b[:i]+fn+'\n}\n'
open(S+'lanes/CB2/r/DBTRY/u.cpp','w').write(b)
