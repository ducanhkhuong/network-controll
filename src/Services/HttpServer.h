#ifndef HTTP_SERVER_H
#define HTTP_SERVER_H

#include <string>
#include "../Controller/LedController.h"

class HttpServer {
public:
    HttpServer(int port, LedController* ledCtrl);
    void start();

private:
    int port;
    LedController* ledCtrl;
};

#endif
