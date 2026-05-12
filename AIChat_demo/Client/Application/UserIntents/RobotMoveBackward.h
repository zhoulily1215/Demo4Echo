#ifndef ROBOT_MOVE_BACKWARD_H
#define ROBOT_MOVE_BACKWARD_H

#ifdef __arm__
#include <json/json.h>
#else
#include <jsoncpp/json/json.h>
#endif

namespace RobotMoveBackward {
    void Move(const Json::Value& arguments);
}

#endif