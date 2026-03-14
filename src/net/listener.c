#include "net/listener.h"
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <errno.h>

void listener_init(UdpListener *l, const char *host, int port)
{
    memset(l, 0, sizeof(*l));
    l->fd   = -1;
    l->port = port;
    strncpy(l->host, host, sizeof(l->host) - 1);
}

int listener_bind(UdpListener *l)
{
    /* TASK-7: Implement this function.
     * 1. socket(AF_INET, SOCK_DGRAM, 0)
     * 2. setsockopt SO_REUSEADDR
     * 3. Build sockaddr_in from l->host and l->port
     *    Use INADDR_ANY if host is empty or "0.0.0.0"
     * 4. bind()
     * 5. Store fd in l->fd, return 0 on success, -1 on error */
    (void)l;
    errno = ENOSYS;
    return -1;
}

int listener_recv(UdpListener *l, char *buf)
{
    if (l->fd < 0) return -1;
    ssize_t n = recv(l->fd, buf, LISTENER_BUF_SIZE - 1, 0);
    if (n < 0) return -1;
    buf[n] = '\0';
    return (int)n;
}

void listener_close(UdpListener *l)
{
    if (l->fd >= 0) { close(l->fd); l->fd = -1; }
}
