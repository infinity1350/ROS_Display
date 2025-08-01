#ifndef IMU_PARSER_HPP
#define IMU_PARSER_HPP

#include <geometry_msgs/msg/quaternion.hpp>
#include <tf2/LinearMath/Quaternion.h>
#include <tf2/LinearMath/Matrix3x3.h>

inline void quaternioToRPY(
    const geometry_msgs::msg::Quaternion &q,
    double &roll, double &pitch, double &yaw)
{
    tf2::Quaternion tf_q(q.x, q.y, q.z, q.w);
    tf2::Matrix3x3(tf_q).getRPY(roll, pitch, yaw);
}

#endif