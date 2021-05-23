#include "access_queue.h"
#include <filesystem>
#include <boost/process.hpp>
#include <boost/log/trivial.hpp>
#include <fmt/format.h>

std::optional<std::filesystem::path> get_script(const std::string& script)
{
    //cache found scripts
    static std::map<std::string, std::optional<std::filesystem::path>> found_scripts;

    auto cached_path = found_scripts.find(script);
    if(cached_path != found_scripts.end()){
        return cached_path->second;
    }

    namespace bp = boost::process;
    std::optional<std::filesystem::path> full_path = bp::search_path(script).string();


    if(full_path->empty()){
        full_path = std::filesystem::absolute(std::filesystem::path("scripts") / script);
        if(!std::filesystem::exists(*full_path)){
            full_path.reset();
        }
    }
    found_scripts[script] = full_path;
    return full_path;
}

bool access_queue::enqueue(const access_request& request) {
        std::lock_guard guard(m_queue_mutex);
        m_queue.push(request);

        if(!m_is_processing){
            process();
        }

        return true;
    }

void access_queue::process() {

        std::thread processor ([this](){
            m_is_processing = true;
            while(!m_queue.empty()){
                auto request = m_queue.front();
                m_queue.pop();
            }
            m_is_processing = false;
        });
        processor.detach();
    }

bool access_queue::repo_script(const std::string& script_path, const std::string& database, const std::string& package)
{
    namespace bp = boost::process;

    auto script = get_script(script_path);

    if(!script.has_value()){return false;}

    auto child = bp::child(script.value().string(),database, package, bp::std_out > bp::null, bp::std_err > bp::null);
    child.wait();

    return child.exit_code() == 0;
}

bool access_queue::repo_add(const branch_t& branch, const repo_t& repo, const package& pkg)
{
    BOOST_LOG_TRIVIAL(info) << fmt::format("Adding {2} to {0}/{1}", branch, repo, pkg.filename());
    return repo_script("repo-add",
                       m_paths->database(branch,repo).string()+".tar.xz",
                       m_paths->package(branch,repo,pkg.filename()).string());
}

bool access_queue::repo_remove(const branch_t& branch, const repo_t& repo, const package& pkg)
{
    BOOST_LOG_TRIVIAL(info) << fmt::format("Removing {2} from {0}/{1}", branch, repo, pkg.name());
    return repo_script("repo-remove",
                       m_paths->database(branch,repo).string()+".tar.xz",
                       pkg.name());
}
