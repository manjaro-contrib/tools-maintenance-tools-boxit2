#pragma once
#include <protos/filesystem.grpc.pb.h>
#include <types.h>
#include <package.h>
#include <services/service_base.h>

class fs_accessor : public service_base<FileSystem>
{
public:
    fs_accessor(std::shared_ptr<grpc::ChannelInterface> channelIf)
        : service_base<FileSystem>(channelIf)
    {}

    std::set<branch_t> get_root();
    std::set<repo_t> get_branch(const branch_t& branch);
    std::set<std::string> get_repo_packages(const branch_t& branch, const repo_t& repo);

    int write(const branch_t& branch,const repo_t& repo, const package& pkg, off_t offset, std::istream& data){
        WriteReply repl;
        auto ctx = context();
        auto writer = m_stub->WritePackage(ctx.get(), &repl);
        WriteRequest rq;

        auto md = rq.mutable_metadata();
        md->set_repo(repo);
        md->set_branch(branch);
        md->set_package_name(pkg.filename());
        md->set_offset(offset);


        writer->Write(rq);


        while(data){
            WriteRequest rq1;
            auto block = rq1.mutable_data_block();

            char buffer[1024];
            int n = 1024;
            if(!data.read(buffer, 1024)){
                n = data.gcount();
            }

            block->set_data(buffer,n);
            block->set_size(n);


            writer->Write(rq1);

        }
        printf("Writes done");


        writer->WritesDone();
        auto status = writer->Finish();

        return 0;
    }
};
