# ROS2_Begin

Ubuntu 24.04 + ROS 2 Jazzy 입문 강의 예제 모음입니다.
각 폴더에 소스코드와 설명 문서(README.md)가 들어 있습니다.

| # | 주제 | 폴더 | 패키지 | 영상 |
|---|---|---|---|---|
| 1 | ROS 2 정적 파라미터 (Static Parameter) 생성 | [static_parameter](./static_parameter) | `cpp_parameters_tutorial` | [YouTube](https://www.youtube.com/watch?v=lVZIvJRQKiA) |

---

## 사용 방법

```bash
mkdir -p ~/ros2_ws/src && cd ~/ros2_ws/src
git clone https://github.com/seejokim1/ROS2_Begin.git
cd ~/ros2_ws && colcon build && source install/setup.bash
```

> **빌드 전에 확인하세요**
> - ROS 2 환경을 먼저 불러옵니다: `source /opt/ros/jazzy/setup.bash`
> - 파이썬 가상환경(venv)이 켜져 있으면 끄세요: `deactivate`
>   (가상환경이 켜진 채로 빌드하면 `No module named 'catkin_pkg'` 같은 오류가 날 수 있습니다)
> - 이미 받아 둔 저장소를 최신으로 바꾸려면: `cd ~/ros2_ws/src/ROS2_Begin && git pull`

---

## 패키지 검증

빌드가 끝나면 아래 순서대로 모든 패키지가 제대로 동작하는지 확인합니다.
**새 터미널을 열 때마다** 먼저 환경을 불러오세요.

```bash
source /opt/ros/jazzy/setup.bash
source ~/ros2_ws/install/setup.bash
```

### 0. 빌드 결과 확인 (공통)

```bash
cd ~/ros2_ws
colcon list                          # 저장소 안의 패키지 목록
ros2 pkg list | grep -E "cpp_parameters_tutorial"
```

✅ 기대 결과: `cpp_parameters_tutorial` 이 출력됩니다.
빌드 도중 오류가 있었다면 `colcon build --event-handlers console_direct+` 로 자세한 로그를 확인하세요.

---

### 1. `cpp_parameters_tutorial` — ROS 2 정적 파라미터

#### 1-1. 실행 파일 · 설치 파일 확인

```bash
ros2 pkg executables cpp_parameters_tutorial
ls $(ros2 pkg prefix cpp_parameters_tutorial)/share/cpp_parameters_tutorial/launch
ls $(ros2 pkg prefix cpp_parameters_tutorial)/share/cpp_parameters_tutorial/config
```

✅ 기대 결과

```
cpp_parameters_tutorial basic_parameter_node
parameter_launch.py  yaml_parameter_launch.py
params.yaml
```

#### 1-2. 기본값으로 실행

```bash
ros2 run cpp_parameters_tutorial basic_parameter_node
```

✅ 기대 결과: `String Parameter: default_string`, `Int Parameter: 0`, `Bool Parameter: false`, `Vector Parameter[0..2]: 1, 2, 3`
확인 후 **Ctrl+C**로 종료합니다.

#### 1-3. 명령줄에서 값 덮어쓰기

```bash
ros2 run cpp_parameters_tutorial basic_parameter_node --ros-args \
  -p parameter_string:="vision_ros2" \
  -p parameter_int:=100 \
  -p parameter_bool:=true \
  -p parameter_vector:="[10, 20, 30]"
```

✅ 기대 결과: `vision_ros2`, `100`, `true`, `10, 20, 30` → **Ctrl+C**로 종료

#### 1-4. YAML 파일로 실행 (`--params-file`)

```bash
ros2 run cpp_parameters_tutorial basic_parameter_node --ros-args \
  --params-file $(ros2 pkg prefix cpp_parameters_tutorial)/share/cpp_parameters_tutorial/config/params.yaml
```

✅ 기대 결과: `vision_from_yaml`, `99`, `true`, `7, 8, 9` → **Ctrl+C**로 종료

> ⚠️ `--params-file config/params.yaml` 처럼 짧게 쓰면 현재 폴더에 `config/`가 없어서 오류가 납니다.
> 위처럼 `ros2 pkg prefix`로 설치 경로를 지정하세요.

#### 1-5. 런치 파일로 실행

```bash
ros2 launch cpp_parameters_tutorial parameter_launch.py
```

✅ 기대 결과: `vision_launched`, `42`, `true`, `100, 200, 300` → **Ctrl+C**로 종료

```bash
ros2 launch cpp_parameters_tutorial yaml_parameter_launch.py
```

✅ 기대 결과: `vision_from_yaml`, `99`, `true`, `7, 8, 9` → **이번에는 종료하지 말고 그대로 둡니다**

#### 1-6. 실행 중 조회 · 변경 (`ros2 param`) — 새 터미널에서

1-5의 노드를 켜 둔 채로 **Ctrl+Alt+T**로 새 터미널을 열고 실행합니다.

```bash
source /opt/ros/jazzy/setup.bash
source ~/ros2_ws/install/setup.bash

ros2 param list /basic_parameter_node
ros2 param get /basic_parameter_node parameter_string
ros2 param set /basic_parameter_node parameter_string "new_vision"
ros2 param get /basic_parameter_node parameter_string
```

✅ 기대 결과

```
  parameter_bool
  parameter_int
  parameter_string
  parameter_vector
  ...
String value is: vision_from_yaml
Set parameter successful
String value is: new_vision
```

> 같은 터미널에서 노드를 Ctrl+C로 끈 뒤 `ros2 param`을 실행하면, 노드가 없어서 아무것도 나오지 않습니다.
> 반드시 **노드를 켜 둔 상태에서 다른 터미널**로 확인하세요.

#### 1-7. 검증 체크리스트

| 항목 | 명령 | 확인 |
|---|---|---|
| 패키지 인식 | `ros2 pkg list` | ☐ |
| 기본값 실행 | `ros2 run ... basic_parameter_node` | ☐ |
| 명령줄 오버라이드 | `--ros-args -p ...` | ☐ |
| YAML 파일 실행 | `--ros-args --params-file ...` | ☐ |
| 런치 (딕셔너리) | `parameter_launch.py` | ☐ |
| 런치 (YAML) | `yaml_parameter_launch.py` | ☐ |
| 실행 중 조회 · 변경 | `ros2 param list / get / set` | ☐ |

---

## 자주 겪는 문제

| 증상 | 해결 |
|---|---|
| `Package 'cpp_parameters_tutorial' not found` | `source ~/ros2_ws/install/setup.bash` 를 실행했는지 확인 |
| `No such file or directory: install/setup.bash` | `cd ~/ros2_ws` 로 이동한 뒤 실행 |
| `No module named 'catkin_pkg'` (빌드 오류) | 가상환경 끄기 `deactivate` → `source /opt/ros/jazzy/setup.bash` → 다시 빌드 |
| `--params-file` 파일을 못 찾음 | `$(ros2 pkg prefix cpp_parameters_tutorial)/share/...` 전체 경로 사용 |
| `ros2 param` 결과가 비어 있음 | 노드가 실행 중인지, 다른 터미널에서 조회하는지 확인 |
| 다른 패키지 때문에 전체 빌드 실패 | 이 저장소만 빌드: `colcon build --packages-select cpp_parameters_tutorial` |
| `git clone` 시 `already exists` | 이미 받아져 있음 → `cd ~/ros2_ws/src/ROS2_Begin && git pull` |

---
**Engineering Academy by Prof. See Jo Kim** · [YouTube @SeeJo-Kim](https://www.youtube.com/@SeeJo-Kim) · [seejokim.org](https://seejokim.org)
