"""sw.py : switch sets of 0x00B2D330: the function itself (bytes, differing bytes) and its GetFrame copy"""
import os,sys,subprocess; K=os.path.dirname(os.path.abspath(__file__)); T=K+'/t/'; h=open(T+'h.cpp').read(); i=h.index('#define')
ALL='STATICBLOCKS_TEXTURE_HELPERS CIVCOUNTEDPOINTER CIVCOUNTEDPOINTER_GET CIVCOUNTEDPOINTER_RESET_ADOPT CRESOURCELIST CRESOURCE_TOUCHRESOURCE CGRAPHICINFOFRAME_GETFRAME CGRAPHICINFO_SPRITE CGRAPHICINFO_PASS22_SPRITE CGRAPHICINFOFRAME_CURRENTLOADEDMIPMAP CGRAPHICDATABANK_PEEKGRAPHIC PRELOAD_COMPLETED_BANK_PASS29'.split()
def run(s,n='s',text=None):
    t=text or h; open(T+n+'.cpp','w').write(t[:i]+''.join('#define FABLE_RETAIL_%s\n'%x for x in s)+t[i:])
    e=subprocess.run(['bash',K+'/cc.sh',T+n+'.cpp',T+n+'.obj'],capture_output=True,text=True).stdout
    if e.strip(): return 'NO OBJECT '+e.strip()[-110:]
    a=subprocess.run(['python3',K+'/sib.py',T+n+'.obj'],capture_output=True,text=True).stdout.split('\n')[0]; b=[l for l in subprocess.run(['python3',K+'/chk.py',T+n+'.obj','0041c260=GetFrame@CGraphicInfoFrame'],capture_output=True,text=True).stdout.split('\n') if '|' in l]
    return a[:60]+' | GetFrame '+(b[0].split()[1]+' '+b[0].split('|')[1][10:] if b else '-')
if __name__=='__main__':
    for x in ALL: print('without',x,run([y for y in ALL if y!=x]),flush=True)
