#include "boost/program_options.hpp"
#include <boost/asio.hpp>
#include <protos/auth.pb.h>
#include <protos/user.pb.h>
#include <protos/package.pb.h>
#include <array>
#include <iostream>
namespace po = boost::program_options;
using namespace boost::asio::ip;
auto main() -> int{
    
    boost::asio::io_context ctx;
    boost::asio::ip::tcp::socket socket(ctx);

    PullRequest req;
    
    req.set_branch("unstable");

    tcp::resolver resolver(ctx);
    auto resolved = resolver.resolve("localhost", "5000");

    boost::asio::connect(socket, resolved);
    boost::asio::streambuf buffer;
    auto buf =  buffer.prepare(102400);
    std::ostream stream(&buffer);

    stream<<int(1);

    req.SerializeToOstream(&stream);

    socket.send(buf);

    int size = socket.receive(buf);

    std::istream istream(&buffer);
    PullReply repl;

    repl.ParseFromIstream(&istream);
    auto pt = repl.package_tree_size();

   std::cout<<pt<<std::endl;
    return 0;
}
