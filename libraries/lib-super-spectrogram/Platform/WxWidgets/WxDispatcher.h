/**********************************************************************

  Audacity: A Digital Audio Editor

  WxDispatcher.h

  Guilherme Pavelski

*******************************************************************/

#pragma once

#include <wx/event.h>

#include "Core/Interfaces/IDispatcher.h"

class WxDispatcher : public IDispatcher
{
public:
    explicit WxDispatcher(wxEvtHandler& handler)
        : m_handler(handler)
    {
    }

    void Post(
        std::function<void()> callback
    ) override
    {
        m_handler.CallAfter(
            std::move(callback)
        );
    }

private:
    wxEvtHandler& m_handler;
};
