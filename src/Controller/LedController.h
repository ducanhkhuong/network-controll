#ifndef LED_CONTROLLER_H
#define LED_CONTROLLER_H

#include <string>

class LedController {
public:
    explicit LedController(const std::string& ledPath);
    void turnOn();
    void turnOff();
    void toggle();
    bool isOn() const;

private:
    std::string path;
    bool state = false;
};

#endif
