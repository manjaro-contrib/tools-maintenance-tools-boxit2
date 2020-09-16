#include "package.h"
#include <algorithm>

evr evr::parse(const std::string& evr_string)
{
    evr result;

    auto s = evr_string.find(':');


    if(s != std::string::npos) {
        result.epoch = evr_string.substr(0, s-1);

        if(result.epoch.empty()) {
            result.epoch = "0";
        }
    } else {
       result.epoch = "0";
       s = -1;
    }
    auto se = evr_string.find('-',s+1);

    result.version = evr_string.substr(s+1,se-s-1);

    result.release = evr_string.substr(se+1);
    return result;
}

evr package::version(){
    auto last_dash = m_file_name.find_last_of("-");
    auto pre_last_dash = m_file_name.find_last_of("-", last_dash-1);
    auto pre_pre_last_dash = m_file_name.find_last_of("-", pre_last_dash-1);

    return evr::parse(m_file_name.substr(pre_pre_last_dash+1, last_dash-pre_pre_last_dash-1));
}
