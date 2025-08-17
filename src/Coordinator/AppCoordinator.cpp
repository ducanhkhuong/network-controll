#include "AppCoordinator.h"
#include "../Utils/Log.h"

AppCoordinator::AppCoordinator()
    : ledController("/sys/class/leds/red-led/brightness"),
      httpServer(8080, &ledController) 
{
    Log::Create("network-controller.log", true, false, Log::DEBUG);
    LOG_INFO("AppCoordinator initialized at %s %s", __DATE__, __TIME__);
}

void AppCoordinator::run() {
    LOG_INFO("Application starting...");
    httpServer.start();
}
