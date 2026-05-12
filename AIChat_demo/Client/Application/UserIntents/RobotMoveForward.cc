#include "RobotMoveForward.h"
#include "../../Utils/user_log.h"

// 声明外部 C 函数
// extern "C" {
//     void motion_set_target(float distance_cm, float angle_deg);
// }

namespace RobotMoveForward {
    void Move(const Json::Value& arguments) {
        float distance = 0.0f;
        if (arguments.isMember("distance") && arguments["distance"].isNumeric()) {
            distance = arguments["distance"].asFloat();
        }
        if (distance > 0) {
            USER_LOG_INFO("RobotMoveForward: distance = %.1f cm", distance);
            // motion_set_target(distance, 0.0f);
        } else {
            USER_LOG_WARN("RobotMoveForward: invalid distance");
        }
    }
}