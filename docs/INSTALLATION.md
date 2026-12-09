# Installation and execution

NAVIX-AGV is a ROS 2 Jazzy simulation project using Gazebo Harmonic, RViz2, Nav2, ros2_control and a local MQTT dashboard. The custom ROS nodes are written in C++.

## 1. Prerequisites

Ubuntu 24.04, ROS 2 Jazzy (desktop installation), Gazebo Harmonic through ROS vendor packages, RViz2 for robot visualisation and debugging, Git, colcon, rosdep and Node.js 22 with npm. Install ROS 2 using the official Jazzy installation instructions before continuing.

```bash
sudo apt update
sudo apt install git python3-colcon-common-extensions python3-rosdep ros-jazzy-rviz2 ros-jazzy-ros-gz ros-jazzy-gz-ros2-control ros-jazzy-ros2-controllers ros-jazzy-navigation2 ros-jazzy-nav2-bringup ros-jazzy-slam-toolbox ros-jazzy-xacro ros-jazzy-teleop-twist-keyboard mosquitto mosquitto-clients libpaho-mqtt-dev libpaho-mqttpp-dev nlohmann-json3-dev
```

`apt update` refreshes package indexes; `apt install` installs the named dependencies. `sudo` grants administrative privileges. Initialize rosdep once with `sudo rosdep init` if not already initialized; `rosdep update` refreshes its dependency database.

## 2. Clone and build

```bash
git clone --branch feature/navix-genesis-development https://github.com/Nadeer133/NAVIX-AGV.git ~/navix_ws
cd ~/navix_ws
source /opt/ros/jazzy/setup.bash
rosdep install --from-paths src --ignore-src -r -y
colcon build --symlink-install
source install/setup.bash
```

`git clone --branch` selects the development branch and creates the workspace; `cd` enters it. `source` loads environment settings. `rosdep install --from-paths src` resolves package dependencies, `--ignore-src` skips packages already in the workspace, `-r` continues after errors and `-y` accepts installation prompts. Review any errors before building. `colcon build --symlink-install` builds packages with symlinked install resources where supported.

## 3. Local MQTT broker

Create `/etc/mosquitto/conf.d/agv_dashboard.conf` with the following contents (administrator privileges required):

```conf
listener 1883 127.0.0.1
protocol mqtt
listener 9001 127.0.0.1
protocol websockets
allow_anonymous true
```

```bash
sudo systemctl restart mosquitto
systemctl status mosquitto
```

`systemctl restart` reloads the broker service with the configuration; `status` checks its state. This anonymous configuration is for local simulation only; do not expose it to a network.

## 4. Launch NAVIX

In a terminal sourced with the workspace environment:

```bash
ros2 launch agv_bringup AGV_launch.xml
```

`ros2 launch` executes the named launch file from `agv_bringup`. Wait for Gazebo, ROS controllers, localization and navigation to initialize. RViz2 supports URDF/Xacro model development and validation, TF frame inspection, LiDAR scan visualisation, occupancy maps, costmaps and planned navigation paths. In RViz2, use **2D Pose Estimate** to set the initial pose if needed, then use the navigation goal tool to assign a reachable destination. The launch configuration determines the world and map; keep them consistent.

## 5. Start the dashboard

In another terminal:

```bash
cd ~/navix_ws/agv_fleetmonitoringsystem
npm ci
npm run dev
```

`npm ci` installs dependencies from the lockfile; `npm run dev` starts Vite. Open the local address printed by Vite (normally http://localhost:5173). Confirm live telemetry before using simulation fault controls. The broker uses TCP 1883 for the C++ bridge and WebSocket 9001 for the browser.

## 6. Demonstration and checks

- Assign a navigation goal and observe the vehicle and dashboard.
- Inject a primary channel fault: expect FAIL_OP and continued navigation through the secondary channel.
- Inject a dual-channel fault: expect ERROR and protective stopping.
- Restore communication: expect NORMAL; if the previous mission aborted, observe conditional goal recovery.

```bash
ros2 topic echo /agv_healthstate
ros2 topic echo /agv_actvlidarchnl
mosquitto_sub -h localhost -t 'fleet/agv_001/#' -v
```

`ros2 topic echo` prints messages from the specified ROS topic. `mosquitto_sub` subscribes to MQTT; `-h` selects the broker host, `-t` the topic filter (`#` includes descendants), and `-v` prints topic names with payloads. Stop these commands with Ctrl+C.

If the dashboard shows old content, verify the Vite working directory and browser port. If ROS loads packages from another workspace, start a clean terminal and source only Jazzy and NAVIX. No ROS rebuild is needed for frontend-only text changes.

**Reproduction status:** This guide reflects the project setup and development notes; a fresh-machine installation using this exact sequence has not been independently tested.
