#pragma once
#include <streambuf>
#include <grpc++/grpc++.h>
#include <protos/filesystem.grpc.pb.h>
#include <boost/log/trivial.hpp>
class grpc_streambuf : public std::streambuf {

public:
    grpc_streambuf(grpc::ServerReader<WriteRequest>* reader) : m_message_reader (reader)
    {}

    // basic_streambuf interface
protected:

    bool reload() {
            WriteRequest rq;
            if(!m_message_reader->Read(&rq)){
                return false;
            }

            if(rq.content_case()!=WriteRequest::ContentCase::kDataBlock){
                throw std::invalid_argument("You should read metadata first");
            }
            BOOST_LOG_TRIVIAL(info) << "Read " << rq.data_block().size() << " bytes";

            m_data_buffer = rq.data_block().data();

            setg(m_data_buffer.data(),&m_data_buffer.front(), &m_data_buffer.back()+1);

            return true;

    }



    std::streamsize xsgetn(char* s, std::streamsize n) override
    {
        for (std::streamsize i = 0; i != n; ++i) {
            if (gptr() == egptr()) {
                return i;
            }
            *s++ = *_M_in_cur++;
        }
        return n;
    }
    virtual int_type underflow() override
    {
        return (gptr() == egptr() && !reload()) ? traits_type::eof() : *_M_in_cur;
    }

    int_type uflow() override
    {
        return (gptr() == egptr() && !reload()) ? traits_type::eof() : *_M_in_cur++;
    }

private:
    std::string m_data_buffer;
    grpc::ServerReader<WriteRequest>* m_message_reader;

};
