#include "repo_source.h"


#include "pacman_db_parser.h"


#include <cstdlib>
#include <iostream>
#include <string>
#include <fstream>
#include "global.h"

#include <archive_reader.hpp>

#include <boost/beast/core.hpp>
#include <boost/beast/http.hpp>
#include <boost/beast/version.hpp>
#include <boost/asio/connect.hpp>
#include <boost/asio/streambuf.hpp>
#include <boost/asio/ip/tcp.hpp>
#include <boost/algorithm/string.hpp>

namespace beast = boost::beast;
namespace http = beast::http;
namespace net = boost::asio;
using tcp = net::ip::tcp;

repo_source::repo_source(const repo_source::endpoint &ep):m_ep(ep)
{

}

void repo_source::download_to_pool(const std::string &package_name)
{
    std::vector<package> result;

    net::io_context ioc;

    tcp::resolver resolver(ioc);
    beast::tcp_stream stream(ioc);

    auto const results = resolver.resolve(m_ep.host, std::to_string(m_ep.port));

    stream.connect(results);

    http::request<http::string_body> req
    {
        http::verb::get,
                m_ep.target+package_name,
                10
    };
    req.set(http::field::host, m_ep.host);
    req.set(http::field::user_agent, BOOST_BEAST_VERSION_STRING);

    http::write(stream, req);

    beast::flat_buffer buffer;

    http::response_parser<http::vector_body<char>> res;

    res.body_limit(std::numeric_limits<uint64_t>::max());

    std::ofstream myfile;
    myfile.open (Global::pool_path.string()+"/"+package_name, std::ios::out | std::ios::binary);

    std::cout<<"downloading "<<m_ep.target+package_name<<"... ";


    while(!res.is_done()){

//        if(res.is_header_done()){
//            std::cout<<"progress: "<<double(res.content_length().get()-res.content_length_remaining().get())*100.0/double(res.content_length().get())
//                    <<"%"<<"\n";
//        }
        http::read_some(stream, buffer, res);
    }
    std::cout<<"OK\n";
    beast::error_code ec;
    stream.socket().shutdown(tcp::socket::shutdown_both, ec);

    if(ec && ec != beast::errc::not_connected)
        throw beast::system_error{ec};

    myfile.write(res.get().body().data(),res.get().body().size());

    myfile.flush();
    myfile.close();
}

std::vector<package> repo_source::get_avaiable_packages()
{
    std::vector<package> result;

    net::io_context ioc;

    tcp::resolver resolver(ioc);
    beast::tcp_stream stream(ioc);

    auto const results = resolver.resolve(m_ep.host, std::to_string(m_ep.port));

    stream.connect(results);

    http::request<http::string_body> req
    {
        http::verb::get,
                m_ep.target+"core.db.tar.gz",
                10
    };
    req.set(http::field::host, m_ep.host);
    req.set(http::field::user_agent, BOOST_BEAST_VERSION_STRING);

    http::write(stream, req);

    beast::flat_buffer buffer;

    http::response<http::vector_body<uint8_t>> res;

    http::read(stream, buffer, res);

    beast::error_code ec;
    stream.socket().shutdown(tcp::socket::shutdown_both, ec);

    if(ec && ec != beast::errc::not_connected)
        throw beast::system_error{ec};

    moor::ArchiveReader reader(res.body().data(), res.body().size());
    auto data = reader.ExtractNext();

    while(data.first.length() > 0)
    {

        if(boost::ends_with(data.first, "/desc")){

            pacman_db_parser parser{{std::move(reinterpret_cast<char*>(data.second.data()))}};

            result.emplace_back(package{
                                    parser["FILENAME"]
                                });
        }
        data = reader.ExtractNext();
    }
    return result;
}
