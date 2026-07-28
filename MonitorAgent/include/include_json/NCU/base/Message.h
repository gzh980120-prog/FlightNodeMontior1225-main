#ifndef __MESSAGE_H__
#define __MESSAGE_H__


#include "NCU/InterHead.h"
#include "NCU/BdhCommonTypes.h"


class NCUTIL_API Message
{
protected:
    std::string itsClassName;

public:
    Message(Message& o);
    Message(const NCT_int8* theClassName);
    virtual ~Message(void);

    virtual Message* clone(void);
    const NCT_int8* getClass(void) const;
    virtual bool is(const NCT_int8* theName);
    virtual void toStream(std::ostream& theStream);
    virtual std::string toString(void);
};


#endif

