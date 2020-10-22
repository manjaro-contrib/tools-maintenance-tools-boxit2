#pragma once
#include "routes.h"
#include "client.h"
#include <iostream>
#include <boost/asio.hpp>
class service_base
{
public:
    service_base();

protected:
    template<class TRequest,class TReply>
    static TReply send_data(MessageType type, const TRequest& req){
        boost::asio::streambuf in_buffer, out_buffer;
        std::ostream output(&out_buffer);
        std::istream input(&in_buffer);

        output<<int(type);
        req.SerializeToOstream(&output);


        client::send(in_buffer,out_buffer);


        TReply repl;

        repl.ParseFromIstream(&input);

        return repl;

    }
};
