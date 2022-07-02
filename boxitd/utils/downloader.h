#pragma once

#include <BS_thread_pool.hpp>
#include <cstdint>
#include <curl/curl.h>
#include <filesystem>
#include <queue>
#include <set>
#include <string>
#include <thread>
#include <vector>

namespace bxt::utils {

class downloader {

    struct download_request {
        std::string filename;
        std::string url;
        unsigned short port;
        std::filesystem::path download_directory;
    };

    struct download_response {
        std::filesystem::path filepath;
        unsigned short code;
        CURLcode curl_response;
        std::string data;
    };

public:
    downloader(const std::filesystem::path& download_directory,
        unsigned short download_threads_count = std::thread::hardware_concurrency());

    unsigned short download_threads_count() const;
    const std::filesystem::path& download_directory() const;
    int download_queue_size() const;
    std::string extract_filename(const std::string& url);

    void set_download_threads_count(unsigned short count);
    void enqueue(const std::string& url);
    std::set<std::filesystem::path> download();
    static std::string read(const std::string& url, unsigned short* response_code);

    virtual ~downloader();

private:
    download_response send_request(const download_request& request);

private:
    static size_t write_string_callback(char* data, size_t size, size_t nmemb, std::string* buffer);
    static size_t write_file_callback(void* data, size_t size, size_t nmemb, FILE* stream);

private:
    BS::thread_pool m_download_pool;
    std::queue<download_request> m_download_queue;
    std::filesystem::path m_download_directory;
    std::mutex m_download_mutex;
    std::atomic<bool> m_running;
};

}
