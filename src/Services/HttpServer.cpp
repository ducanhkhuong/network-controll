#include "HttpServer.h"
#include "../Utils/Log.h"
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>

#define BUF_SIZE 2048

HttpServer::HttpServer(int port, LedController* ledCtrl) : port(port), ledCtrl(ledCtrl) {}

void HttpServer::start() {
    int server_fd, new_socket;
    struct sockaddr_in address{};
    int opt = 1;
    char buffer[BUF_SIZE];

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(port);

    bind(server_fd, (struct sockaddr*)&address, sizeof(address));
    listen(server_fd, 10);

    LOG_INFO("HTTP Server running on port %d", port);

    while (true) {
        socklen_t addrlen = sizeof(address);
        new_socket = accept(server_fd, (struct sockaddr*)&address, &addrlen);
        memset(buffer, 0, sizeof(buffer));
        read(new_socket, buffer, BUF_SIZE);

        if (strncmp(buffer, "GET / ", 6) == 0) {
            const char* html =
                "HTTP/1.1 200 OK\r\n"
                "Content-Type: text/html\r\n\r\n"
                "<html><body>"
                "<h1>LED Control</h1>"
                "<button onclick=\"fetch('/toggle')\">Toggle LED</button>"
                "</body></html>";
            write(new_socket, html, strlen(html));
            LOG_INFO("Served main page");
        }
        else if (strncmp(buffer, "GET /toggle", 11) == 0) {
            ledCtrl->toggle();
            const char* resp = "HTTP/1.1 200 OK\r\nContent-Length:2\r\n\r\nOK";
            write(new_socket, resp, strlen(resp));
        }
        else {
            const char* resp = "HTTP/1.1 404 Not Found\r\n\r\n";
            write(new_socket, resp, strlen(resp));
            LOG_WARN("Unhandled request: %s", buffer);
        }

        close(new_socket);
    }
}
