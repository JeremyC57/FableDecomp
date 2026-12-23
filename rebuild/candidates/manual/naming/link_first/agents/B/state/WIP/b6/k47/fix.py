exec(open('/opt/fable_lane/p9_b6/tools/fixcommon.py').read())
O=[]
oracle(O); catalog([])
findings2([a for a,_ in O],{}); diffcopy('k47')
selfleaf('00bfb590 0047d21c 0064b668 0064d6a8 00659164 0065b0b4 00896a30'.split())
logs('k47/DEFINERS.tsv')
wr('NOHOME_BOOK.tsv','symbol\tshape\tsource\tnote\n'
'??_GCMovableResource@@UAEPAXI@Z\taddr:009d5110\tB_DELDTOR_4\tslot 0 of the CMovableResource class table 0x0129B860, which 0x00BDF720 stores; no landed row\n')
