"""real_fix.py: tables whose own spelling of the base differs from the PDB's (base in a namespace) -> work/real.pkl"""
import pickle,os
R=os.environ['S']+'/research/RS2/work/'; r=pickle.load(open(R+'real.pkl','rb'))
for c in ('CTCInventoryClothing','CTCInventoryExperience','CTCInventoryMap'): r['??_7%s@@6BCTCInventoryBase@@@'%c]=('??_7%s@@6BCTCInventoryBase@NInventory@@@'%c,'??_7%s@@6BCBaseClass@@@'%c,False)
r['??_7CTCRandomAppearanceMorph@@6BCTCBase@@@']=('??_7CTCRandomAppearanceMorph@@6BCTCAppearanceMorphBase@@@','??_7CTCRandomAppearanceMorph@@6BCBaseClass@@@',False)
S='@CV_MurderTwistFinalScript@NScript@@@@6B@'
for e in ('ESheriffState','EAssassinState'): r['??_7?$CPersistContext_TransferableComponent@W4%s@@@@6B@'%e]=('??_7?$CPersistContext_TransferableComponent@W4%s%s'%(e,S),None,False)
pickle.dump(r,open(R+'real.pkl','wb'))
