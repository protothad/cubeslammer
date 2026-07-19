#if !defined(SCRAP_H_INCLUDED)
#define SCRAP_H_INCLUDED

#include "FpsEntity.h"


class Scrap : public FpsEntity
{
public:
    Scrap();
    virtual ~Scrap();
    virtual void update(int curtime);
private:
    int amount_;
};

#endif // SCRAP_H_INCLUDED

