#include "server.h"
#include <thread>
#include <protos/auth.pb.h>
#include <boost/asio.hpp>
#include <ostream>
#include <controllers/router.h>
#include <boost/log/trivial.hpp>
#include <utils.h>

server::server(boost::asio::io_context& context, int port):
   m_acceptor(context, boost::asio::ip::tcp::endpoint(boost::asio::ip::tcp::v4(), port)),m_pool(20)
{

}

void server::start()
{
    BOOST_LOG_TRIVIAL(info) << "\n" << utils::box;

    BOOST_LOG_TRIVIAL(info) << "Started BoxIt2 server at " << m_acceptor.local_endpoint();

    while(true){

        auto socket = std::make_unique<boost::asio::ip::tcp::socket>(m_acceptor.accept());
        BOOST_LOG_TRIVIAL(info) << "Incoming connection from: "<<socket->remote_endpoint();
        boost::asio::post(m_pool, [socket{std::move(socket)}](){



            auto ep = socket->remote_endpoint();

            boost::system::error_code ec;

            std::array<std::size_t, 1> incoming_buffer_size;
            boost::asio::read(*socket, boost::asio::buffer(incoming_buffer_size));

            boost::asio::streambuf in_msg;
            std::istream stream(&in_msg);

            auto prepared_buffer = in_msg.prepare(incoming_buffer_size[0]);


            int n = boost::asio::read(*socket, prepared_buffer, ec);
            if(ec && ec != boost::asio::error::eof){
                return;
            }
            in_msg.commit(n);

            boost::asio::streambuf out_msg;

            std::ostream ostream(&out_msg);
            int msgType;
            stream >> msgType;

            if(msgType == 0){
                BOOST_LOG_TRIVIAL(info) << ep << " asked for version";

                ostream << BOXIT_VERSION;

            } else {

                BOOST_LOG_TRIVIAL(info) << ep << " sent message type " << msgType;

                router::routes.at(msgType)(stream,ostream);
            }

            boost::asio::write(*socket, out_msg);

            socket->close();
            BOOST_LOG_TRIVIAL(info) << "Successfully closed connection from "<<ep;

        });
    }
}
