MODEL={'0041c090':'switch FABLE_RETAIL_CGRAPHICINFO_GETBANK_PRIVATE, comment line of the unit','0041c260':'thin row of 0x0041C090, body of engine/CGraphicInfo.h, const as in FableWin.pdb; test calls the const name',
'009ff8d0':'switch FABLE_RETAIL_CGRAPHICINFO_GETBANK_PRIVATE','00b2d330':'text after the debug build, shared GetFrame body; its GetFrame copy equals 0x0041C260','00b2efb0':'shared headers in place of the local classes; new test on the object'}
BASIS={}; CALLERS=[]; RELABEL={}
HOMES={'??$_Destroy@VCGraphicFrame@@@std@@YIXPAVCGraphicFrame@@@Z':'00b2eec0'}
CAND=r'CGRAPHICINFOFRAME_GETFRAME|class CGraphicInfoFrame \{|class CGraphicInfoFrame$|CGraphicInfoFrame::GetFrame\(|CArray<CGraphicFrame>|vector<CGraphicFrame>|_Destroy.*CGraphicFrame|__destroy_aux.*CGraphicFrame'
