#pragma once
#include "routes.h"
#include "client.h"
#include <iostream>
#include <boost/asio.hpp>
class service_base
{
public:
    service_base();

    static std::string get_version(){
        boost::asio::streambuf in_buffer, out_buffer;
        std::ostream output(&out_buffer);
        std::istream input(&in_buffer);

        output<<MessageType::Version;

        client::send(in_buffer,out_buffer);

        std::string result;

        input >> result;

        return result;
    }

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
    template<class TRequest>
    static void connect(MessageType type,
                        const TRequest& request,
                        std::function<void(std::istream&)> callback)
    {

    }

};
