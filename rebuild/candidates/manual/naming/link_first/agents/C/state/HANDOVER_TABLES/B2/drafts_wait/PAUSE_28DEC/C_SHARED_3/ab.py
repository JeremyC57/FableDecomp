import subprocess,sys
for l in subprocess.run(['python3','-I','s2/order.py',sys.argv[1]],capture_output=True,text=True).stdout.splitlines():
    sz,sel,n=l.split(' ',2)
    for a,b in (('U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@','<JJ>'),('U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@','<CL>'),('U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWS@@J@std@@@std@@','<CW>'),('U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@','<CW>'),('U?$pair@QAVCComponent@NUISystem@@PAV12@@std@@','<KK>'),('U?$pair@QAVCComponent@NUISystem@@J@std@@','<KJ>'),('U?$pair@$$CBJJ@std@@','<LL>'),('PAVCComponent@NUISystem@@','K'),('_Rb_tree','tree')): n=n.replace(a,b)
    if int(sz)>7: print(sz,sel,n[:110])
