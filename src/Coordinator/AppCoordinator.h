#ifndef APP_COORDINATOR_H
#define APP_COORDINATOR_H

#include "../Controller/LedController.h"
#include "../Services/HttpServer.h"

class AppCoordinator {
public:
    AppCoordinator();
    void run();

private:
    LedController ledController;
    HttpServer httpServer;
};

#endif
