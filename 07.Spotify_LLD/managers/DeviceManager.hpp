
#pragma once

#include <iostream>
#include <stdexcept>

#include "../device/IAudioOutputDevice.hpp"
#include "../enums/DeviceType.hpp"
#include "../factories/DeviceFactory.hpp"

class DeviceManager {
private:
    static DeviceManager* instance;

    IAudioOutputDevice* currentOutputDevice;

    DeviceManager() {
        currentOutputDevice = nullptr;
    }

public:
    static DeviceManager* getInstance() {
        if (instance == nullptr) {
            instance = new DeviceManager();
        }
        return instance;
    }

    void connect(DeviceType deviceType) {
        if (currentOutputDevice) {
            delete currentOutputDevice;
            currentOutputDevice = nullptr;
        }

        currentOutputDevice = DeviceFactory::createDevice(deviceType);

        switch (deviceType) {
            case DeviceType::BLUETOOTH:
                std::cout << "Bluetooth device connected\n";
                break;

            case DeviceType::WIRED:
                std::cout << "Wired device connected\n";
                break;

            case DeviceType::HEADPHONES:
                std::cout << "Headphones connected\n";
                break;
        }
    }

    IAudioOutputDevice* getOutputDevice() {
        if (!currentOutputDevice) {
            throw std::runtime_error("No output device is connected.");
        }

        return currentOutputDevice;
    }

    bool hasOutputDevice() const {
        return currentOutputDevice != nullptr;
    }
};
