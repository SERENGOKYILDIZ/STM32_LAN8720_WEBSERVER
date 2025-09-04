#include "lwip/tcp.h"
#include "lwip/ip_addr.h"
#include "lwip/netif.h"
#include "main.h"
#include "usart_printf.h"

extern struct netif gnetif;

#define WEB_PORT 80

static err_t http_accept(void *arg, struct tcp_pcb *newpcb, err_t err);
static err_t http_sent(void *arg, struct tcp_pcb *tpcb, u16_t len);
static err_t http_recv(void *arg, struct tcp_pcb *tpcb, struct pbuf *p, err_t err);

void webserver_init(void)
{
    struct tcp_pcb *pcb = tcp_new();
    tcp_bind(pcb, IP_ADDR_ANY, WEB_PORT);
    pcb = tcp_listen(pcb);
    tcp_accept(pcb, http_accept);

    printf("Web server started on port 80\r\n");
}

static err_t http_accept(void *arg, struct tcp_pcb *newpcb, err_t err)
{
    tcp_recv(newpcb, http_recv);
    tcp_sent(newpcb, http_sent);
    return ERR_OK;
}

static err_t http_recv(void *arg, struct tcp_pcb *tpcb, struct pbuf *p, err_t err)
{
    if (!p) { tcp_close(tpcb); return ERR_OK; }

    tcp_recved(tpcb, p->tot_len);

    char webpage[] =
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/html\r\n"
        "Connection: close\r\n"
        "\r\n"
        "<html><body>"
        "<h1>STM32 Web Server</h1>"
        "<p>Link: UP</p>"
        "<p>IP: 192.168.0.50</p>"
        "</body></html>";

    tcp_write(tpcb, webpage, sizeof(webpage)-1, TCP_WRITE_FLAG_COPY);
    tcp_output(tpcb);

    pbuf_free(p);
    tcp_close(tpcb);

    return ERR_OK;
}

static err_t http_sent(void *arg, struct tcp_pcb *tpcb, u16_t len)
{
    return ERR_OK;
}
