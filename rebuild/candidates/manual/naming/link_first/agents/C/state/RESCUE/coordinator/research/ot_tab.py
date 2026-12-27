import re,struct,sys,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad'
exe=open(S+"/dl/game/Fable The Lost Chapters/Fable.exe",'rb').read()
pe=struct.unpack_from('<I',exe,0x3c)[0];n=struct.unpack_from('<H',exe,pe+6)[0];o=pe+24+struct.unpack_from('<H',exe,pe+20)[0]
secs=[struct.unpack_from('<IIII',exe,o+40*i+8) for i in range(n)]
def rd(va):
    r=va-0x400000
    for vs,rva,rs,ra in secs:
        if rva<=r<rva+rs: return struct.unpack_from('<I',exe,ra+r-rva)[0]
K=S+'/codex_review/kits/C_OTHTAB_1'
t=open(K+'/README.md').read().split('**Class tables, slots before')[1]
for l in t.splitlines():
    m=re.match(r'\| (0x[0-9A-F]{8}) \| `(.*?)` \| (\d+) \|',l)
    if m:
        va=int(m[1],16);c=int(m[3])
        sl=[rd(va+4*i) for i in range(c)]
        ok=all(0x401000<=x<0x122f000 for x in sl)
        print(m[1],m[2],c,'code ok' if ok else 'BAD',' next %08x'%rd(va+4*c),'prev %08x'%rd(va-4))
# slot comments
tabs={'CJoystick':0x129c0ec,'CJoystickDX':0x129ea7c,'CKeyboardDX':0x129ea60,'CNavigatorAStar':0x129cccc,'CNavigatorManager':0x129ca84,'CInputManagerDX':0x129d620,'MicroThread_MicroThreadInfo':0x129b928,'CEngineSceneEnumeratorResetVisibilityRatio':0x12a12f4,'NEntityEvents_CEventShownItem':0x12723d8,'NEntityEvents_CEventKnockedOut':0}
for c,va in tabs.items():
    if not va: continue
    for l in open(K+f'/stage/rebuild/include/engine/{c}.h'):
        m=re.search(r'slot (\d+).*?(0x[0-9A-Fa-f]{8})',l)
        if m:
            g=rd(va+4*int(m[1])); w=int(m[2],16)
            if g!=w: print('DIFF',c,m[1],m[2],'%08x'%g)
print('expr slot3 %08x'%rd(0x1274240+12), 'knocked/killed %08x %08x'%(rd(0x1272334),rd(0x127233c)))
