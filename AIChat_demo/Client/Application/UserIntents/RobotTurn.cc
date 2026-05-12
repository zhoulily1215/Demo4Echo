#include "RobotTurn.h"
#include "../../Utils/user_log.h"

// extern "C" {
//     void motion_set_target(float distance_cm, float angle_deg);
// }

namespace RobotTurn {
    void Move(const Json::Value& arguments) {
        float angle = 0.0f;
        if (arguments.isMember("angle") && arguments["angle"].isNumeric()) {
            angle = arguments["angle"].asFloat();
        }
        if (angle != 0) {
            USER_LOG_INFO("RobotTurn: angle = %.1f deg", angle);
            // motion_set_target(0.0f, angle);
        } else {
            USER_LOG_WARN("RobotTurn: invalid angle");
        }
    }
}