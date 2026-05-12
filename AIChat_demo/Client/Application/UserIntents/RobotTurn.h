#ifndef ROBOT_TURN_H
#define ROBOT_TURN_H

#ifdef __arm__
#include <json/json.h>
#else
#include <jsoncpp/json/json.h>
#endif

namespace RobotTurn {
    void Move(const Json::Value& arguments);
}

#endif