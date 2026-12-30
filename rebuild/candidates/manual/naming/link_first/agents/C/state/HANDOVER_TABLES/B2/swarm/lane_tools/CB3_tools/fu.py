import os,subprocess,sys
sys.path[:0]=[os.environ['LT']+'/naming_batch',os.environ['LT']+'/coordinator']
import decl_check as DC
T=os.environ['L']+'/nv/tch/'; HD=open(T+'007b7a70.cpp').read().split('void CTCOverheadDisplay')[0]
V={
'a':'        if ((float)--value->first <= -E)\n            value = {k}.erase(value);\n        else\n            ++value;\n',
'b':'        std::pair<long, float>& p = *value;\n        --p.first;\n        if ((float)p.first <= -E)\n            value = {k}.erase(value);\n        else\n            ++value;\n',
'c':'        (*value).first--;\n        if ((*value).first <= -E)\n            value = {k}.erase(value);\n        else\n            ++value;\n',
'd':'        if (--(*value).first <= -E)\n            value = {k}.erase(value);\n        else\n            ++value;\n',
'e':'        long& frames = value->first;\n        --frames;\n        if (frames <= -E)\n            value = {k}.erase(value);\n        else\n            ++value;\n',
'f':'        long frames = --value->first;\n        if (frames <= -E)\n            value = {k}.erase(value);\n        else\n            ++value;\n',
'g':'        value->first = value->first - 1;\n        if (value->first <= -E)\n            value = {k}.erase(value);\n        else\n            ++value;\n',
'h':'        if ((value->first -= 1) <= -E)\n            value = {k}.erase(value);\n        else\n            ++value;\n',
}
for n in sys.argv[1:] or V:
    b=''.join(('    CValueList::iterator value = ' if k=='DamageValues' else '    value = ')+k+'.begin();\n    while (value != '+k+'.end()) {\n'+V[n].replace('{k}',k).replace('-E','-g_OverheadValueExpiryFrames')+'    }\n' for k in('DamageValues','RepairValues','RenownValues'))
    p=T+'v.cpp';o=T+'v.obj'; open(p,'w').write(HD+'void CTCOverheadDisplay::FrameUpdate()\n{\n'+b+'}\n')
    if os.path.exists(o): os.remove(o)
    subprocess.run(['python3','-I',os.environ['LT']+'/c32x/fx/cc.py',p,o],capture_output=True,text=True,env={**os.environ,'FABLE_HDR_OVERLAY':T+'ov'})
    if not os.path.exists(o): print(n,'no obj'); continue
    s,y=DC.read(o); q=[bytes(s[i]['raw']) for q,i in DC._key(s).items() if 'FrameUpdate@CTCO' in str(q[2])][0]
    y=subprocess.run(['python3','-I','-B',os.environ['LT']+'/pk_all/pk_all.py',o,'007b7a70','--leaf=x','--tsv'],capture_output=True,text=True).stdout.splitlines()[0]
    print(n,len(q),y[60:180],flush=True)
