#include "server.h"
#include <thread>
#include <protos/auth.pb.h>
#include <boost/asio.hpp>
#include <ostream>
#include "router.h"

using namespace boost::asio;
server::server(boost::asio::io_context& context, int port):
   acceptor_(context, ip::tcp::endpoint(ip::tcp::v4(), port)),pool_(20)
{

}

void server::start()
{
    while(true){

        auto socket = std::make_unique<ip::tcp::socket>(acceptor_.accept());

        boost::asio::post(pool_, [socket{std::move(socket)}](){
            boost::asio::streambuf in_msg;
            std::istream stream(&in_msg);
            auto bufs = in_msg.prepare(102400);
            int n = socket->receive(bufs);
            in_msg.commit(n);

            boost::asio::streambuf out_msg;

            std::ostream ostream(&out_msg);
            bufs = out_msg.prepare(102400);
            int msgType;
            stream >> msgType;
            router::routes.at(msgType)(stream,ostream);

            socket->send(bufs);
        });
    }
}
