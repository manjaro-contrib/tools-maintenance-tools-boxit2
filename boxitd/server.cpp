#include "server.h"
#include <thread>
#include <protos/auth.pb.h>
#include <boost/asio.hpp>
#include <ostream>
#include <controllers/router.h>
#include <boost/log/trivial.hpp>
#include <utils.h>
#include <grpc++/grpc++.h>

void server::start()
{
    auto endpoint = "0.0.0.0:"+std::to_string(m_port);
    BOOST_LOG_TRIVIAL(info) << "\n" << utils::box;

    BOOST_LOG_TRIVIAL(info) << "Started BoxIt2 server at " << endpoint;

    grpc::ServerBuilder builder;
    
    builder.AddListeningPort(endpoint,grpc::InsecureServerCredentials());
    builder.RegisterService(new package_controller);
    builder.RegisterService(new fs_controller);
    builder.RegisterService(new user_controller);
    builder.RegisterService(new log_controller);


    auto server = builder.BuildAndStart();
    

    server->Wait();
    
//     while(true){
// 
//         auto socket = std::make_unique<boost::asio::ip::tcp::socket>(m_acceptor.accept());
//         BOOST_LOG_TRIVIAL(info) << "Incoming connection from: "<<socket->remote_endpoint();
//         boost::asio::post(m_pool, [socket{std::move(socket)}](){
// 
// 
// 
//             auto ep = socket->remote_endpoint();
// 
//             boost::system::error_code ec;
// 
//             std::array<std::size_t, 1> incoming_buffer_size;
//             boost::asio::read(*socket, boost::asio::buffer(incoming_buffer_size));
// 
//             boost::asio::streambuf in_msg;
//             std::istream stream(&in_msg);
// 
//             auto prepared_buffer = in_msg.prepare(incoming_buffer_size[0]);
// 
// 
//             int n = boost::asio::read(*socket, prepared_buffer, ec);
//             if(ec && ec != boost::asio::error::eof){
//                 return;
//             }
//             in_msg.commit(n);
// 
//             boost::asio::streambuf out_msg;
// 
//             std::ostream ostream(&out_msg);
//             int msgType;
//             stream >> msgType;
// 
//             if(msgType == 0){
//                 BOOST_LOG_TRIVIAL(info) << ep << " asked for version";
// 
//                 ostream << BOXIT_VERSION;
// 
//             } else {
// 
//                 BOOST_LOG_TRIVIAL(info) << ep << " sent message type " << msgType;
// 
//                 router::routes.at(msgType)(stream,ostream);
//             }
// 
//             boost::asio::write(*socket, out_msg);
// 
//             socket->close();
//             BOOST_LOG_TRIVIAL(info) << "Successfully closed connection from "<<ep;
// 
//         });
//     }
}
