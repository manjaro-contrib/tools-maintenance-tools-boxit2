#include "downloader.h"

#include "Url.h"
#include <curl/curl.h>

namespace bxt::utils {

downloader::downloader(const std::filesystem::path& download_directory, unsigned short download_threads_count)
    : m_download_pool(download_threads_count)
    , m_download_directory(download_directory)
{
}

unsigned short downloader::download_threads_count() const
{
    return m_download_pool.get_thread_count();
}

const std::filesystem::path& downloader::download_directory() const
{
    return m_download_directory;
}

int downloader::download_queue_size() const
{
    return m_download_queue.size();
}

std::string downloader::extract_filename(const std::string& url)
{
    auto parser = homer6::Url(url);
    auto url_path = parser.getPath();

    return std::filesystem::path(url_path).filename();
}

void downloader::set_download_threads_count(unsigned short count)
{
    std::scoped_lock<std::mutex> _guard(m_download_mutex);

    if (count <= std::thread::hardware_concurrency())
        m_download_pool.reset(count);
}

void downloader::enqueue(const std::string& url)
{
    std::scoped_lock<std::mutex> _guard(m_download_mutex);

    auto parser = homer6::Url(url);

    download_request request;

    request.filename = extract_filename(url) + ".tmp";
    request.url = parser.toString();
    request.port = parser.getPort();
    request.download_directory = m_download_directory;

    m_download_queue.push(request);
}

std::set<std::filesystem::path> downloader::download()
{
    auto downloaded_files = std::set<std::filesystem::path>();

    if (!m_running) {

        m_running = true;

        while (!m_download_queue.empty()) {
            auto request = m_download_queue.front();

            auto result = m_download_pool.submit(std::bind(&downloader::send_request, this, request));
            auto response = result.get();

            if (response.curl_response == CURLE_OK && response.code == 200) {

                auto real_filename = response.filepath.stem();
                auto real_filepath = response.filepath.parent_path() / real_filename;

                std::filesystem::rename(response.filepath, real_filepath);

                downloaded_files.emplace(real_filepath);

            } else {

                std::filesystem::remove(response.filepath);
            }

            m_download_queue.pop();
        }

        m_download_pool.wait_for_tasks();

        m_running = false;
    }

    return downloaded_files;
}

std::string downloader::read(const std::string& url, unsigned short* response_code)
{
    std::string response;

    CURL* handle = curl_easy_init();

    if (handle) {

        curl_easy_setopt(handle, CURLOPT_URL, url.c_str());
        curl_easy_setopt(handle, CURLOPT_WRITEFUNCTION, &downloader::write_string_callback);
        curl_easy_setopt(handle, CURLOPT_WRITEDATA, &response);

        curl_easy_perform(handle);

        curl_easy_getinfo(handle, CURLINFO_RESPONSE_CODE, response_code);

        curl_easy_cleanup(handle);
    }

    return response;
}

downloader::download_response downloader::send_request(const download_request& request)
{
    download_response response;

    CURL* handle;

    handle = curl_easy_init();

    if (handle) {
        auto filepath = request.download_directory / request.filename;

        FILE* file_handle = fopen(filepath.c_str(), "wb");

        if (file_handle) {

            curl_easy_setopt(handle, CURLOPT_URL, request.url.c_str());
            curl_easy_setopt(handle, CURLOPT_WRITEFUNCTION, &downloader::write_file_callback);
            curl_easy_setopt(handle, CURLOPT_WRITEDATA, file_handle);

            response.filepath = filepath;
            response.curl_response = curl_easy_perform(handle);

            curl_easy_getinfo(handle, CURLINFO_RESPONSE_CODE, &response.code);

            fclose(file_handle);
            curl_easy_cleanup(handle);
        }
    }

    return response;
}

size_t downloader::write_string_callback(char* data, size_t size, size_t nmemb, std::string* buffer)
{
    auto realsize = size * nmemb;

    buffer->append(data, realsize);

    return realsize;
}

size_t downloader::write_file_callback(void* data, size_t size, size_t nmemb, FILE* stream)
{
    return fwrite(data, size, nmemb, stream);
}

downloader::~downloader()
{
    for (const auto& entry : std::filesystem::directory_iterator(m_download_directory)) {
        if (entry.is_regular_file() && entry.path().extension() == ".temp") {
            std::filesystem::remove(entry);
        }
    }
}

}
