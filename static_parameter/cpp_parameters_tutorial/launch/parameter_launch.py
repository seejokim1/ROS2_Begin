from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    return LaunchDescription([
        Node(
            package='cpp_parameters_tutorial',
            executable='basic_parameter_node',
            name='basic_parameter_node',
            output='screen',
            emulate_tty=True,
            parameters=[{
                'parameter_string': 'vision_launched',
                'parameter_int': 42,
                'parameter_bool': True,
                'parameter_vector': [100, 200, 300]
            }]
        )
    ])
