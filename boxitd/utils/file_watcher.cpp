#include "file_watcher.h"
#include <boost/log/trivial.hpp>
#include <unistd.h>

//structure size * max filename size * max events at one time;
static const int buffer_size = sizeof (inotify_event)* 255 * 1024;

file_watcher::file_watcher():
    m_inotify_handle_fd(inotify_init1(IN_CLOEXEC))
{
    m_main_loop_thread = std::thread{
            [this](){
                while(true){
                    char buffer[buffer_size];
                    auto length = read( m_inotify_handle_fd, buffer, buffer_size );
                    int i = 0;
                    while ( i < length ) {
                        inotify_event *event = ( inotify_event * ) &buffer[ i ];

                        auto [string, handler] = m_watch_handlers[event->wd];

                        BOOST_LOG_TRIVIAL(info) << "FileWatcher :: " << string << " notified.";

                        handler(event);
                        i += sizeof (inotify_event) + event->len;
                    }

                }

            }
        };


}

file_watcher::~file_watcher()
{
    for(const auto &el : m_watch_handlers){
        inotify_rm_watch( m_inotify_handle_fd, el.first );
    }
    close(m_inotify_handle_fd);
}

void file_watcher::add_watch(const std::string &str, std::function<void(inotify_event *)> handler, uint32_t mask)
{
    int wd = inotify_add_watch(m_inotify_handle_fd, str.c_str(), mask);

   m_watch_handlers.emplace(wd, std::make_pair(str,handler));

}
