#include <boost/asio/ip/tcp.hpp>
#include <boost/asio/thread_pool.hpp>
class server{

public:
    server(boost::asio::io_context& context, int port = 5000);


    void start();
private:
    boost::asio::ip::tcp::acceptor m_acceptor;
    boost::asio::thread_pool m_pool;
};
