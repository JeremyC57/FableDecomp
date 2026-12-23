// engine/CTCDoor.h: goes in at the end of the class body; nothing changes for a file that does not define the macro
// class CTCDoor
#ifdef FABLE_RETAIL_CTCDOOR_CLOSE_DECL
protected:
    void Close();
#endif
// class CTCDoor
#ifdef FABLE_RETAIL_CTCDOOR_ISCLOSED_DECL
public:
    bool IsClosed() const;
#endif
// class CTCDoor
#ifdef FABLE_RETAIL_CTCDOOR_OPEN_DECL
protected:
    void Open(bool);
#endif
// class CTCDoor
#ifdef FABLE_RETAIL_CTCDOOR_POSTVANDALISMCRIMEIFDESTROYED_DECL
public:
    bool PostVandalismCrimeIfDestroyed() const;
#endif
