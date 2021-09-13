#include "archive_reader.h"


archive_reader::archive_reader(const std::filesystem::path &file)
{
    archive_read_support_filter_all(m_archive.get());
    archive_read_support_format_all(m_archive.get());

    auto status = archive_read_open_filename(m_archive.get(), file.c_str(), 1024);

    if(status != ARCHIVE_OK){
        throw archive_exception(archive_error_string(m_archive.get()));
    }

}

archive_reader::archive_reader(void *data, int size)
{
    archive_read_support_filter_all(m_archive.get());
    archive_read_support_format_all(m_archive.get());

    auto status =archive_read_open_memory(m_archive.get(), data, size);

    if(status != ARCHIVE_OK){
        throw archive_exception(archive_error_string(m_archive.get()));
    }
}
