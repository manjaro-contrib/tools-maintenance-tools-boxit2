#include <boost/asio.hpp>
#include "boost/log/trivial.hpp"
#include <iostream>
#include "global.h"
#include <filesystem>
#include <utils/fs_watcher.h>
#include <utils.h>
#include <services/user_service.h>
#include <services/permissions_service.h>
#include "server.h"

int main()
{
    try
    {
        boost::asio::io_context io_context;

        auto server_port = global::settings.get<int>("port").value_or(5000);

        boxit2::server boxit_server(server_port);

#if NO_SSL
        boxit_server.run();
#else
        boxit_server.run(true);
#endif

    }
    catch (const std::exception& e)
    {
        BOOST_LOG_TRIVIAL(error) << e.what();
        return 1;
    }

    return 0;
}
