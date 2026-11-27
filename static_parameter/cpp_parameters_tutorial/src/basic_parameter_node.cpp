#include <rclcpp/rclcpp.hpp>
#include <string>
#include <vector>

class BasicParameterNode : public rclcpp::Node
{
public:
    BasicParameterNode() : Node("basic_parameter_node")
    {
        // 1. 파라미터 선언 및 기본값 설정 (ROS2 필수 단계)
        this->declare_parameter<std::string>("parameter_string", "default_string");
        this->declare_parameter<int>("parameter_int", 0);
        this->declare_parameter<bool>("parameter_bool", false);
        this->declare_parameter<std::vector<int64_t>>("parameter_vector", std::vector<int64_t>{1, 2, 3});

        // 2. 파라미터 값 가져오기
        std::string param_str = this->get_parameter("parameter_string").as_string();
        int param_int = this->get_parameter("parameter_int").as_int();
        bool param_bool = this->get_parameter("parameter_bool").as_bool();
        std::vector<int64_t> param_vec = this->get_parameter("parameter_vector").as_integer_array();

        // 3. 로그 출력
        RCLCPP_INFO(this->get_logger(), "String Parameter: %s", param_str.c_str());
        RCLCPP_INFO(this->get_logger(), "Int Parameter: %d", param_int);
        RCLCPP_INFO(this->get_logger(), "Bool Parameter: %s", param_bool ? "true" : "false");
        for (size_t i = 0; i < param_vec.size(); ++i) {
            RCLCPP_INFO(this->get_logger(), "Vector Parameter[%zu]: %ld", i, param_vec[i]);
        }
    }
};

int main(int argc, char** argv)
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<BasicParameterNode>());
    rclcpp::shutdown();
    return 0;
}
