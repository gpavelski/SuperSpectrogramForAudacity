/**********************************************************************

  Audacity: A Digital Audio Editor

  WxStringUtils.h

  Guilherme Pavelski

*******************************************************************/

#pragma once

#include <string>
#include <wx/string.h>

namespace WxStringUtils
{
    inline std::string ToUtf8(const wxString& value)
    {
        return value.ToStdString(wxConvUTF8);
    }

    inline wxString FromUtf8(const std::string& value)
    {
        return wxString::FromUTF8(value);
    }
}
