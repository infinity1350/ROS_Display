#include "display/lcd_driver.hpp"
#include <wiringPiI2C.h>
#include <unistd.h>
#include <iostream>

#define LCD_CMD_CLEAR 0x01
#define LCD_CMD_HOME 0x02

LCDDriver::LCDDriver(int i2c_addr) : lcd_addr_(i2c_addr), i2c_fd_(-1) {}

bool LCDDriver::init()
{
    i2c_fd_ = wiringPiI2CSetup(lcd_addr_);
    if(i2c_fd_ < 0){
        std::cerr << "Failed to initialize I2C communication with LCD at address " 
        return false;
    }

    sendCommand(0x33); // Initialize LCD in 4-bit mode
    sendCommand(0x32); // Set to 4-bit mode
    sendCommand(0x28); // 2 lines, 5x8 font
    sendCommand(0x0C); // Display ON, Cursor OFF
    sendCommand(0x00); // Clear display
    clear(); // Clear display to start fresh

    std::cerr <<" LCD initialized successfully at address " std::endl;
    return true;
}

void LCDDriver::sendCommand(uint8_t cmd)
{
    wiringPiI2CWriteReg8(i2c_fd_, 0x00, cmd);
    usleep(1000); // Wait for command to be processed
}

void LCDDriver::sendData(uint8_t data)
{
    wiringPiI2CWriteReg8(i2c_fd_, 0x01, data);
    usleep(1000); // Wait for data to be processed
}

void LCDDriver::clear()
{
    sendCommand(LCD_CMD_CLEAR);
    usleep(2000); // Wait for the clear command to complete
}

void LCDDriver::printLine(int row, const std::string &text)
{
    static const int row_offsets[2] = {0x00, 0xC0}; // Offsets for 2-line LCD
    if(row > 1) row = 1; // Limit to 2 rows
    sendCommand(row_offsets[row]); // Set DDRAM address

    for(char c : text)
    {
        sendData(c);
    }
}
