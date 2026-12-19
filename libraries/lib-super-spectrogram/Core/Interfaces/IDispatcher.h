/**********************************************************************

  Audacity: A Digital Audio Editor

  IDispatcher.h

  Guilherme Pavelski

*******************************************************************/

#pragma once

#include <functional>

class IDispatcher
{
public:
    virtual ~IDispatcher() = default;

    virtual void Post(
        std::function<void()> callback
    ) = 0;
};
