# ROS 2 정적 파라미터 (Static Parameter) 생성하기

> 📺 **YouTube 강의**: [ROS 2 정적 파라미터 생성!](https://www.youtube.com/@SeeJo-Kim) ← 영상 주소로 바꿔 주세요
> 🧰 **환경**: Ubuntu 24.04 LTS · ROS 2 Jazzy · C++ (rclcpp) · ament_cmake

ROS 2 노드에서 **파라미터를 선언(declare)하고 → 읽고(get) → 실행할 때 덮어쓰는(override)** 전 과정을 다룹니다.
명령줄 인자(`--ros-args -p`), `ros2 param` 명령, Python 런치 파일, YAML 설정 파일까지 모두 실습합니다.

---

## 1. ROS 1과 무엇이 다른가요?

| 구분 | ROS 1 | ROS 2 |
|---|---|---|
| 구조 | 마스터(`roscore`)가 있는 중앙 집중형 | 마스터가 없는 **분산형** |
| 파라미터 저장 위치 | 마스터의 **전역 파라미터 서버** | 각 **노드 안** (노드 단위로 격리) |
| 사용 전 선언 | 필요 없음 | **반드시 `declare_parameter()`로 선언** |
| 이름 구분 | `/전역`, `~로컬`, `상대` (물결표 `~`) | 노드 이름이 곧 네임스페이스 (`/노드이름` + 파라미터) |
| 빌드 시스템 | catkin | **ament_cmake** + colcon |

> 💡 선언하지 않은 파라미터를 `get_parameter()`로 읽으면
> `rclcpp::exceptions::ParameterNotDeclaredException` 예외가 발생합니다.

---

## 2. 폴더 구조

```
static_parameter/
├── README.md
└── cpp_parameters_tutorial/          ← ROS 2 패키지
    ├── CMakeLists.txt
    ├── package.xml
    ├── src/
    │   └── basic_parameter_node.cpp  ← 파라미터 선언 · 조회 노드
    ├── launch/
    │   ├── parameter_launch.py       ← 딕셔너리로 파라미터 전달
    │   └── yaml_parameter_launch.py  ← YAML 파일로 파라미터 전달
    └── config/
        └── params.yaml
```

---

## 3. 빠른 시작

### 3-1. 워크스페이스에 내려받기

```bash
mkdir -p ~/ros2_ws/src
cd ~/ros2_ws/src
git clone https://github.com/seejokim1/ROS2_Begin.git
```

> colcon은 `src` 아래 폴더를 재귀적으로 찾기 때문에, 저장소 안의 `cpp_parameters_tutorial` 패키지를 자동으로 인식합니다.

### 3-2. 빌드

```bash
cd ~/ros2_ws
source /opt/ros/jazzy/setup.bash
colcon build --packages-select cpp_parameters_tutorial
source install/setup.bash
```

> 처음부터 패키지를 직접 만들어 보고 싶다면 아래 명령으로 빈 패키지를 만든 뒤 파일을 채워 넣으세요.
> ```bash
> cd ~/ros2_ws/src
> ros2 pkg create --build-type ament_cmake cpp_parameters_tutorial --dependencies rclcpp
> ```

---

## 4. 코드 설명 — `src/basic_parameter_node.cpp`

노드는 `rclcpp::Node`를 **상속**한 클래스로 만들고, 생성자 안에서 세 단계를 거칩니다.

```cpp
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
        ...
    }
};
```

| 단계 | 함수 | 설명 |
|---|---|---|
| ① 선언 | `declare_parameter<타입>(이름, 기본값)` | 파라미터 이름과 기본값을 등록합니다. **ROS 2에서는 필수**입니다. |
| ② 조회 | `get_parameter(이름).as_*()` | `as_string()`, `as_int()`, `as_bool()`, `as_integer_array()`처럼 타입에 맞는 함수로 값을 꺼냅니다. |
| ③ 출력 | `RCLCPP_INFO(...)` | 값이 제대로 들어왔는지 로그로 확인합니다. |

지원하는 주요 타입은 다음과 같습니다.

| C++ 선언 타입 | 꺼내는 함수 | 예시 |
|---|---|---|
| `std::string` | `as_string()` | `"default_string"` |
| `int` | `as_int()` | `0` |
| `bool` | `as_bool()` | `false` |
| `std::vector<int64_t>` | `as_integer_array()` | `[1, 2, 3]` |

---

## 5. 빌드 설정

### `CMakeLists.txt` 핵심

```cmake
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)

add_executable(basic_parameter_node src/basic_parameter_node.cpp)   # 실행 파일 생성
ament_target_dependencies(basic_parameter_node rclcpp)              # rclcpp 링크

install(TARGETS basic_parameter_node                                # 실행 파일 설치
  DESTINATION lib/${PROJECT_NAME})

install(DIRECTORY launch config                                     # 런치 · 설정 파일 설치
  DESTINATION share/${PROJECT_NAME})
```

- `install(TARGETS ...)`가 없으면 `ros2 run`이 실행 파일을 찾지 못합니다.
- `install(DIRECTORY launch config ...)`가 없으면 `ros2 launch`와 YAML 경로 찾기(`get_package_share_directory`)가 실패합니다.

### `package.xml` 핵심

```xml
<buildtool_depend>ament_cmake</buildtool_depend>
<depend>rclcpp</depend>
<exec_depend>launch</exec_depend>
<exec_depend>launch_ros</exec_depend>
```

> 영상 코드에 런치 파일 실행용 `launch`, `launch_ros` 의존성을 추가했습니다.

---

## 6. 실행하기

### 6-1. 기본값으로 실행

```bash
ros2 run cpp_parameters_tutorial basic_parameter_node
```

```
[INFO] [...] [basic_parameter_node]: String Parameter: default_string
[INFO] [...] [basic_parameter_node]: Int Parameter: 0
[INFO] [...] [basic_parameter_node]: Bool Parameter: false
[INFO] [...] [basic_parameter_node]: Vector Parameter[0]: 1
[INFO] [...] [basic_parameter_node]: Vector Parameter[1]: 2
[INFO] [...] [basic_parameter_node]: Vector Parameter[2]: 3
```

### 6-2. 실행할 때 값 덮어쓰기 (`--ros-args -p`)

```bash
ros2 run cpp_parameters_tutorial basic_parameter_node --ros-args \
  -p parameter_string:="vision_ros2" \
  -p parameter_int:=100 \
  -p parameter_bool:=true \
  -p parameter_vector:="[10, 20, 30]"
```

```
[INFO] [...] [basic_parameter_node]: String Parameter: vision_ros2
[INFO] [...] [basic_parameter_node]: Int Parameter: 100
[INFO] [...] [basic_parameter_node]: Bool Parameter: true
[INFO] [...] [basic_parameter_node]: Vector Parameter[0]: 10
...
```

### 6-3. 실행 중에 조회 · 변경 (`ros2 param`)

노드를 띄워 둔 채로 **새 터미널**에서 실행하세요.

```bash
source ~/ros2_ws/install/setup.bash

ros2 param list
ros2 param get /basic_parameter_node parameter_string
ros2 param set /basic_parameter_node parameter_string "new_vision"
```

```
String value is: vision_ros2
Set parameter successful
```

> ⚠️ 이 예제 노드는 **생성자에서 한 번만** 값을 읽고 로그를 찍습니다.
> 그래서 `ros2 param set`으로 값을 바꿔도 노드의 로그는 다시 찍히지 않고, `ros2 param get`으로 바뀐 값만 확인할 수 있습니다.
> 값이 바뀔 때마다 반응하게 하려면 파라미터 콜백(`add_on_set_parameters_callback`)을 사용합니다. (다음 강의 주제)

---

## 7. 런치 파일로 관리하기

### 7-1. 딕셔너리로 직접 전달 — `launch/parameter_launch.py`

```python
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
```

```bash
ros2 launch cpp_parameters_tutorial parameter_launch.py
```

### 7-2. YAML 파일로 전달 — `config/params.yaml` + `launch/yaml_parameter_launch.py`

```yaml
basic_parameter_node:          # 노드 이름과 같아야 합니다
  ros__parameters:             # 밑줄 2개 (__)
    parameter_string: "vision_from_yaml"
    parameter_int: 99
    parameter_bool: true
    parameter_vector: [7, 8, 9]
```

```bash
ros2 launch cpp_parameters_tutorial yaml_parameter_launch.py
```

런치 파일 없이 YAML만 바로 넣어 실행할 수도 있습니다.

```bash
ros2 run cpp_parameters_tutorial basic_parameter_node \
  --ros-args --params-file ~/ros2_ws/install/cpp_parameters_tutorial/share/cpp_parameters_tutorial/config/params.yaml
```

---

## 8. 노드 단위 네임스페이스

ROS 2에서 파라미터는 **노드 이름 아래에 완전히 종속**됩니다.
서로 다른 노드가 같은 이름의 파라미터를 가져도 충돌하지 않습니다.

```
/basic_parameter_node   parameter_string = "vision_ros2"
/other_node             parameter_string = "lidar_cfg"     ← 충돌 없음
```

---

## 9. 자주 겪는 문제

| 증상 | 원인 · 해결 |
|---|---|
| `ParameterNotDeclaredException` | `get_parameter()` 전에 `declare_parameter()`를 호출했는지 확인 |
| `Package 'cpp_parameters_tutorial' not found` | 새 터미널마다 `source ~/ros2_ws/install/setup.bash` |
| 런치 파일 · YAML을 못 찾음 | `CMakeLists.txt`의 `install(DIRECTORY launch config ...)` 확인 후 다시 빌드 |
| YAML 값이 적용되지 않음 | YAML 최상위 키가 노드 이름(`basic_parameter_node`)과 같은지, `ros__parameters` 밑줄이 2개인지 확인 |
| `-p` 배열 값 오류 | `parameter_vector:="[10, 20, 30]"`처럼 따옴표로 감싸기 |

---

## 10. 핵심 정리

1. **사전 선언** — ROS 2 파라미터는 `declare_parameter()`로 먼저 선언해야 읽고 쓸 수 있다.
2. **노드 단위 격리** — 모든 파라미터는 노드 네임스페이스 안에서 관리되어 이름 충돌이 없다.
3. **값을 바꾸는 세 가지 방법** — 명령줄 `--ros-args -p`, 실행 중 `ros2 param set`, 런치 파일 · YAML.

---

## 📚 참고 자료 (ROS 2 Jazzy 공식 문서)

- [About Parameters](https://docs.ros.org/en/jazzy/Concepts/Basic/About-Parameters.html)
- [Using parameters in a class (C++)](https://docs.ros.org/en/jazzy/Tutorials/Beginner-Client-Libraries/Using-Parameters-In-A-Class-CPP.html)
- [Understanding parameters (ros2 param)](https://docs.ros.org/en/jazzy/Tutorials/Beginner-CLI-Tools/Understanding-ROS2-Parameters/Understanding-ROS2-Parameters.html)

---

**Engineering Academy by Prof. See Jo Kim** · 국립경국대학교 로봇공학전공
[YouTube @SeeJo-Kim](https://www.youtube.com/@SeeJo-Kim) · [seejokim.org](https://seejokim.org) · [GitHub seejokim1](https://github.com/seejokim1)
