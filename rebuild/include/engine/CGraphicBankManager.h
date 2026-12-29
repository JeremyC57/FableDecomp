#ifndef FABLE_ENGINE_CGRAPHICBANKMANAGER_H
#define FABLE_ENGINE_CGRAPHICBANKMANAGER_H

#include "engine/CBaseClassNonCopyable.h"
#ifndef FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST
#endif
#include "stlport/fable_containers.h"
#if defined(FABLE_RETAIL_CGRAPHICBANKMANAGER_BANKINFO) || defined(FABLE_RETAIL_CGRAPHICBANKMANAGER_OPENGRAPHICBANK)
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CGraphicDataBankInit.h"
class CGraphicDataBank;
#endif

// Retail RTTI at 0x0129C7E4 and the list sentinel initialized by 0x009F8690.
class CGraphicBankManager : public CBaseClassNonCopyable {
public:
    void FrameEnd();
#ifdef FABLE_RETAIL_CGRAPHICBANKMANAGER_DTOR_DECL
    // Opt-in (row 0x009F86C0, which defines it): Ego_r.pdb + FableWin.pdb ??1CGraphicBankManager@@UAE@XZ. Declaration only.
    virtual ~CGraphicBankManager();                                      // 0x009F86C0
#endif
#ifdef FABLE_RETAIL_CGRAPHICBANKMANAGER_BANKINFO
    // Opt-in (row 0x009F8780 std::_Construct<CGraphicBankManager::CGraphicDataBankInfo>): the nested record of Ego_r.pdb, 0x38 bytes. The PDBs
    // keep no access for a nested type; public here because the explicit instantiation names it.
    class CGraphicDataBankInfo {
    public:
        CGraphicDataBankInit              Init;              // +0x00
        CCharString                       BankHandle;        // +0x2C
        CCountedPointer<CGraphicDataBank> GraphicDataBank;   // +0x30
    };
private:
#else
private:
    class CGraphicDataBankInfo;
#endif
    std::list<CGraphicDataBankInfo> GraphicDataBanks;
#ifdef FABLE_RETAIL_CGRAPHICBANKMANAGER_OPENGRAPHICBANK   // opt-in (account C, 2026-12-27, row 0x005BFF07): declaration only, both PDBs
public:
    CCountedPointer<CGraphicDataBank> OpenGraphicBank(const CCharString& name, const CGraphicDataBankInit& init, bool a, bool b);   // 0x009F83D0
#endif
};
FABLE_STATIC_ASSERT_AT(43190,sizeof(CGraphicBankManager)==8);
#endif
