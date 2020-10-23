#include "client.h"
#include "global.h"
using namespace boost::asio::ip;

client::client()
{

}

int client::send(boost::asio::streambuf &ibuffer, boost::asio::streambuf &obuffer)
{
    try{
        boost::asio::io_context ctx;
        boost::asio::ip::tcp::socket socket(ctx);

        tcp::resolver resolver(ctx);
        auto resolved = resolver.resolve(Global::settings["host"].as<std::string>(),
                std::to_string(Global::settings["port"].as<int>(Global::defaultPort)));

        boost::asio::connect(socket, resolved);

        boost::asio::write(socket, obuffer);

        return boost::asio::read(socket, ibuffer);
    } catch (boost::system::system_error & e){
        std::cerr<<"Error connecting to the server\n";
        return 0;
//        e.code()
    }
}
