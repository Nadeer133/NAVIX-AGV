# NAVIX-AGV

### An exploration into autonomous mobility and robotics software 

## About NAVIX

NAVIX is a personal engineering project that started with my curiosity about how autonomous vehicles navigate, make decisions and respond when things go wrong.

Through this project, I am experimenting with ROS 2, autonomous navigation, sensor integration and the various software technologies that come together to make an autonomous mobile system work. 

It is the culmination of self-directed learning, hands-on experimentation and continuous problem-solving in robotics and autonomous systems. Much of this journey involved experimenting with different approaches, encountering failures, understanding their underlying causes and improving my implementations.

Beyond getting a vehicle to navigate autonomously, I wanted to explore what happens when a system encounters a failure during operation. Can the vehicle continue its mission? When should it stop? Can it recover and resume its mission without human intervention?

These questions have shaped much of NAVIX's development, particularly its safety supervision and fault recovery architecture.

NAVIX is also part of my journey towards a career in software development within the autonomous mobility and transportation industry. My intention is to gain practical exposure to the technologies, challenges and engineering principles involved in building reliable autonomous systems.

## What I Have Implemented So Far

- Four-wheel vehicle with front Ackermann steering and rear-wheel traction.
- Autonomous navigation using ROS 2 and Nav2.
- Dual-channel LiDAR fault supervision.
- Automatic sensor channel failover.
- Protective stopping during complete LiDAR communication failure.
- Autonomous mission recovery following sensor restoration.
- Real-time, MQTT-based fleet monitoring dashboard.
- Interactive fault injection for testing vehicle behaviour under failure conditions.

## Exploring Fault-Tolerant Autonomy

One of the main areas of experimentation in NAVIX is maintaining operational continuity during sensor communication failures.

The safety supervision system currently operates in three states:

| Operational State | Vehicle Behaviour |
|---|---|
| **NORMAL** | Operates using the primary LiDAR channel, with the secondary channel on standby. |
| **FAIL_OP** | Switches to the secondary channel when the primary channel fails, allowing continued operation. |
| **ERROR** | Initiates protective stopping when neither channel is available. |

When sensor communication is restored, the system is designed to recover and resume the interrupted navigation mission.

The current simulation uses a single LiDAR source with two independently fault-injectable communication channels. This allows me to experiment with fault detection, channel selection, failover and recovery without introducing unnecessary simulation complexity.

The longer-term idea is to establish a modular architecture that can accommodate independent physical LiDAR sensors.

## Fleet Monitoring System

As the project evolved, I wanted a way to observe the vehicle's operational behaviour without relying entirely on ROS 2 terminals and visualization tools.

This led to the development of a web-based monitoring dashboard that communicates bidirectionally with ROS 2 through MQTT.

The dashboard provides visibility into vehicle health, navigation status, sensor channel selection, vehicle motion and safety-related events. It also allows me to introduce simulated sensor failures and observe how the vehicle responds in real time.

The intention behind the dashboard is not simply to visualize data, but to make the behaviour of the autonomous system easier to understand, monitor and evaluate.

## Technologies Explored

| Area | Technologies |
|---|---|
| Robotics middleware | ROS 2 Jazzy |
| Simulation | Gazebo Harmonic |
| Autonomous navigation | Nav2 |
| Vehicle control | ros2_control, Ackermann Steering Controller |
| Robot modelling | URDF, Xacro |
| Robotics software development | C++ |
| Messaging and communication | MQTT, Eclipse Mosquitto, Eclipse Paho C++ |
| Web-based monitoring | JavaScript, HTML, CSS, MQTT.js, Vite |
| Visualization | RViz 2 |

## Repository Structure

| Directory | Purpose |
|---|---|
| `src/agv_description/` | Vehicle modelling, sensor configuration and visualization |
| `src/agv_bringup/` | Launch files, simulation environments and navigation configurations |
| `src/agv_control/` | Custom C++ nodes, safety supervision, fault injection and MQTT integration |
| `src/agv_interfaces/` | Custom ROS 2 message definitions |
| `agv_fleetmonitoringsystem/` | Web-based monitoring and fault injection interface |

## Project Status

NAVIX is an ongoing engineering and learning project. The core navigation, safety supervision and fleet monitoring functionalities have been implemented and demonstrated in simulation.

My current focus is on systematic verification, understanding the limitations of the existing implementation, improving reproducibility and documenting the engineering decisions made throughout development.

## Final Note

For me, NAVIX is as much about the process of building an autonomous system as it is about the final result.

Understanding why something fails, investigating unexpected behaviour, making architectural decisions and learning how different technologies interact have been some of the most valuable aspects of this project.
