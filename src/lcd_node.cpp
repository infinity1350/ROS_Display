#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/imu.hpp>
#include "display/lcd_driver.hpp"
#include "display/imu_parser.hpp"

using namespace std::placeholders::_1;

class LCDNode : publiic rclcpp::Node
{
    public:
        LcdNode() : Node(lcd_node), lcd_(0x27)
        {
            if(!lcd_.init())
            {
                RCLCPP_ERROR(get_logger(), "Failed to initialize LCD driver");
                rclcpp::shutdown();
                return
            }

            imu_sub_ = create_subscription<sensor_msgs::msg::Imu>(
                "imu/data", 10, std::bind(&LCDNode::imuCallback, this, _1)
            )

            lcd_.printline(0, "Waiting for IMU data...");
        }

    private:
        void imuCallback(const sensor_msgs::msg::Imu:SharedPtr msg)
        {
            double roll, pitch, yaw;
            quaternioToRPY(msg->orinetation, roll, pitch, yaw);

            char line1[16], line2[16];
        }
}