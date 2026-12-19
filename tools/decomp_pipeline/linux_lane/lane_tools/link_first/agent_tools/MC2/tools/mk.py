t=open('src/ce4770.cpp').read()
hdr=t[:t.index('namespace NScript {')]
def mk(addr,fn,fields,en,bid,body):
    s=hdr+'namespace NScript {\nclass CQ_SunnyvaleMasterData {\npublic:\n'+fields+'};\n\nenum { %s = %d };\n\n'%(en,bid)
    s+='class CHeroBoastsScript : public CLevelScriptBase<CQ_SunnyvaleMasterData> {\npublic:\n    void %s(CCharString questName);\n};\n\n'%fn
    s+='void CHeroBoastsScript::%s(CCharString questName)\n{\n'%fn+body+'}\n}   // namespace NScript\n'
    open('src/%s.cpp'%addr,'w').write(s)
WAIT='''Game->DisplayGameInfo("%s");
while (!Game->MsgIsGameInfoClickedPast()) {
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
}
if (IsActiveThreadTerminating())
    return;
'''
def ind(s,n): return ''.join((' '*n+l if l else l)+'\n' for l in s.split('\n')[:-1])
def wait(txt,n): return ind(WAIT%txt,n)
