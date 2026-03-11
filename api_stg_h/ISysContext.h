//ISysContext.h
#pragma once
#include <stgTypes.h>
#include <string.h>
#include <vector>
#include <map>

class IStrategy;

class ISysContext
{
public:
    virtual int Init(IStrategy* pIStrategy) = 0;

    virtual int Start() = 0;

};