#include "client.h"
#include "global.h"
using namespace boost::asio::ip;

client::client()
{

}

int client::send(boost::asio::streambuf &ibuffer, boost::asio::streambuf &obuffer)
{
//    try{
//        boost::asio::io_context ctx;
//        boost::asio::ip::tcp::socket socket(ctx);

//        tcp::resolver resolver(ctx);
//        auto resolved = resolver.resolve(global::settings["host"].as<std::string>(),
//                std::to_string(global::settings["port"].as<int>(global::defaultPort)));

//        boost::asio::connect(socket, resolved);

//        std::array<std::size_t, 1> buffer_size = {obuffer.size()};

//        boost::asio::write(socket,boost::asio::buffer(buffer_size));
//        boost::asio::write(socket, obuffer);
//        boost::system::error_code ec;
//        int size = boost::asio::read(socket, ibuffer, ec);
//        if(!ec || ec == boost::asio::error::eof){
//            return size;
//        }
//        return 0;
//    } catch (boost::system::system_error & e){
//        std::cerr<<"Error connecting to the server: " << e.what() << "\n";
//        return 0;
//    }
}
