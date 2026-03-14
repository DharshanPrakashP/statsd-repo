#ifndef NET_LISTENER_H
#define NET_LISTENER_H

#define LISTENER_BUF_SIZE 512

typedef struct {
    int  fd;
    int  port;
    char host[64];
} UdpListener;

void listener_init(UdpListener *l, const char *host, int port);
int  listener_bind(UdpListener *l);
int  listener_recv(UdpListener *l, char *buf);
void listener_close(UdpListener *l);

#endif /* NET_LISTENER_H */
