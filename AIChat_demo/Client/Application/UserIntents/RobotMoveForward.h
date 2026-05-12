#ifndef ROBOT_MOVE_FORWARD_H
#define ROBOT_MOVE_FORWARD_H

#ifdef __arm__
#include <json/json.h>
#else
#include <jsoncpp/json/json.h>
#endif

namespace RobotMoveForward {
    void Move(const Json::Value& arguments);
}

#endif