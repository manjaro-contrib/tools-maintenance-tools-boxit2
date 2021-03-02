#include "fs_service.h"
#include <global.h>
#include <fstream>
#include <boost/log/trivial.hpp>
fs_service::fs_service()
{

}

std::set<branch_t> fs_service::get_branches()
{
    return global::repository.branches();
}

std::set<repo_t> fs_service::get_repos(const branch_t &branch)
{
    return global::repository.repos();
}

std::set<std::string> fs_service::get_packages(const branch_t &branch, const repo_t &repo)
{
    //TODO maybe do as different grpc endpoints?
    auto pkgs = global::repository.get_pkgs(branch,repo);
    
    auto files = global::repository.get_signatures(branch,repo);
    
    std::transform(pkgs.begin(), pkgs.end(), std::inserter(files,files.end()), [](const package& pkg){return pkg.filename();});
    
    return files;
}

bool fs_service::write(const branch_t &branch, const repo_t &repo, const package &pkg, off_t offset, ::grpc::ServerReader<WriteRequest> *reader)
{
    BOOST_LOG_TRIVIAL(info) << "Started writing " << pkg.filename() << " at 0x" << std::hex << offset;
    auto stream = global::repository.package_stream(branch,repo, pkg);


    stream.seekp(offset, std::ios::beg);

    int64_t size = 0;

    WriteRequest rq;
    while(reader->Read(&rq)){

        if(rq.content_case()!=WriteRequest::ContentCase::kDataBlock){
            BOOST_LOG_TRIVIAL(info) << "You should read metadata first";
            return false;
        }

        stream.write(rq.data_block().data().data(),rq.data_block().size());

        size+=rq.data_block().size();

    }

    stream.close();




    return true;
}

std::ostream fs_service::read(const package &pkg)
{

}

bool fs_service::remove(const branch_t &branch, const repo_t &repo, const package &pkg)
{
    BOOST_LOG_TRIVIAL(info) << "Removing " << branch << "/" << repo << "/" << pkg.filename();

    return global::repository.remove(branch, repo, pkg);


}
