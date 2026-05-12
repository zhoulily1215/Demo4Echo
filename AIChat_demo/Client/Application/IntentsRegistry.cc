#include "IntentsRegistry.h"
#include "UserIntents/RobotMove.h"

#include "UserIntents/RobotMoveForward.h"   // 新增
#include "UserIntents/RobotMoveBackward.h"  // 新增
#include "UserIntents/RobotTurn.h"          // 新增


void IntentsRegistry::RegisterAllFunctions(IntentHandler& intent_handler) {
    // 注册旧函数（保留兼容）
    intent_handler.RegisterFunction("robot_move", RobotMove::Move);
    // 注册新函数
    intent_handler.RegisterFunction("robot_move_forward", RobotMoveForward::Move);
    intent_handler.RegisterFunction("robot_move_backward", RobotMoveBackward::Move);
    intent_handler.RegisterFunction("robot_turn", RobotTurn::Move);
}

Json::Value IntentsRegistry::GenerateRegisterMessage() {
    Json::Value message;
    message["type"] = "functions_register";

    // --- 旧函数 robot_move ---
    Json::Value robot_move;
    robot_move["name"] = "robot_move";
    robot_move["description"] = "让机器人运动";
    Json::Value move_args;
    move_args["direction"] = "字符数据,分别有forward,backward,left和right";
    // move_args["speed"] = "整数数据,表示运动速度";
    // move_args["duration"] = "浮点数,表示运动持续时间（秒）";
    robot_move["arguments"] = move_args;
    message["functions"].append(robot_move);

    // --- 新函数 robot_move_forward ---
    Json::Value move_forward;
    move_forward["name"] = "robot_move_forward";
    move_forward["description"] = "让机器人向前移动指定的距离";
    Json::Value forward_args;
    forward_args["distance"] = "浮点数,表示移动距离（厘米）";
    move_forward["arguments"] = forward_args;
    message["functions"].append(move_forward);

    // --- 新函数 robot_move_backward ---
    Json::Value move_backward;
    move_backward["name"] = "robot_move_backward";
    move_backward["description"] = "让机器人向后移动指定的距离";
    Json::Value backward_args;
    backward_args["distance"] = "浮点数,表示移动距离（厘米）";
    move_backward["arguments"] = backward_args;
    message["functions"].append(move_backward);

    // --- 新函数 robot_turn ---
    Json::Value turn;
    turn["name"] = "robot_turn";
    turn["description"] = "让机器人原地旋转指定的角度";
    Json::Value turn_args;
    turn_args["angle"] = "浮点数,表示旋转角度（度）";
    turn["arguments"] = turn_args;
    message["functions"].append(turn);

    return message;
}