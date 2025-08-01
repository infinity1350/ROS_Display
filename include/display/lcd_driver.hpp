#ifndef LCD_DRIVER_HPP
#define LCD_DRIVER_HPP

#include <string>
#include <cstdint>

class LCDDriver
{
    public:
        LCDDriver(int i2c_addr = 0x27);
        bool init();
        void clear();
        void printLine(int row, const std::string &text);
        
    private:
        int i2c_fd_;
        int i2c_addr_;
        void sendCommand(uint8_t cmd);
        void sendData(uint8_t data);
};

#endif