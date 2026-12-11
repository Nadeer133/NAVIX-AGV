# NAVIX-AGV

### An exploration into autonomous mobility and robotics software

![NAVIX-AGV](docs/images/NAVIX_COVER.png)

## About NAVIX

NAVIX is a personal engineering project that started with my curiosity about how autonomous vehicles navigate, make decisions and respond when things go wrong.

Through this project, I am experimenting with ROS 2, autonomous navigation, sensor integration and the various software technologies that come together to make an autonomous mobile system work.

It is the culmination of self-directed learning, hands-on experimentation and continuous problem-solving in robotics and autonomous systems. Much of this journey involved experimenting with different approaches, encountering failures, understanding their underlying causes and improving my implementations.

Beyond getting a vehicle to navigate autonomously, I wanted to explore what happens when a system encounters a failure during operation. Can the vehicle continue its mission? When should it stop? Can it recover and resume its mission without human intervention?

These questions have shaped much of NAVIX's development, particularly its safety supervision and fault recovery architecture.

NAVIX is also part of my journey towards a career in software development within the autonomous mobility and transportation industry. My intention is to gain practical exposure to the technologies, challenges and engineering principles involved in building reliable autonomous systems.

## Project Showcase

<p align="center">
  <a href="https://youtu.be/ZbTuEHUnRDE">
    <img src="https://img.youtube.com/vi/ZbTuEHUnRDE/hqdefault.jpg" alt="Watch the NAVIX project showcase" width="640">
  </a>
</p>

<p align="center">
  <a href="https://youtu.be/ZbTuEHUnRDE">Watch the full project showcase on YouTube</a>
  — developed and demonstrated entirely in simulation.
</p>

## What I Have Implemented So Far

- Four-wheel vehicle with front Ackermann steering and rear-wheel traction.
- Autonomous navigation using ROS 2 and Nav2, including static and moving obstacle scenarios.
- Urban simulation environment with scripted traffic.
- Dual-channel LiDAR fault supervision.
- Automatic sensor channel failover.
- Protective stopping during complete LiDAR communication failure.
- Autonomous mission recovery following sensor restoration.
- Real-time, MQTT-based fleet monitoring dashboard.
- Interactive fault injection for testing vehicle behaviour under failure conditions.

## System Architecture

![NAVIX system architecture](docs/images/NAVIX_ARCH.png)

The architecture integrates simulation, autonomous navigation, vehicle control, safety supervision and remote monitoring. My custom ROS 2 nodes are implemented in C++.

## Exploring Fault-Tolerant Autonomy

One of the main areas of experimentation in NAVIX is maintaining operational continuity during sensor communication failures.

The safety supervision system currently operates in three states:

| Operational State | Vehicle Behaviour |
|---|---|
| **NORMAL** | Operates using the primary LiDAR channel, with the secondary channel on standby. |
| **FAIL_OP** | Switches to the secondary channel when the primary channel fails and the secondary is available, allowing continued operation. |
| **ERROR** | Initiates protective stopping when neither channel is available. |

When sensor communication is restored, the system is designed to recover and resume the interrupted navigation mission if navigation was aborted.

The current simulation uses a single LiDAR source with two independently fault-injectable communication channels. This allows me to experiment with fault detection, channel selection, failover and recovery without introducing unnecessary simulation complexity.

The longer-term idea is to establish a modular architecture that can accommodate independent physical LiDAR sensors.

### Safety Supervision State Machine

![NAVIX safety supervision state machine](docs/images/NAVIX_SAFETY_STATEMACHINE.svg)

## Fleet Monitoring System

As the project evolved, I wanted a way to observe the vehicle's operational behaviour without relying entirely on ROS 2 terminals and visualization tools.

This led to the development of a web-based monitoring dashboard that communicates bidirectionally with ROS 2 through MQTT.

The dashboard provides visibility into vehicle health, navigation status, sensor channel selection, vehicle motion and safety-related events. It also allows me to introduce simulated sensor failures and observe how the vehicle responds in real time.

The intention behind the dashboard is not simply to visualize data, but to make the behaviour of the autonomous system easier to understand, monitor and evaluate.

## Technical Demonstrations

Eight individual recordings cover system bringup, vehicle control, autonomous navigation, remote monitoring and fault supervision.

[View all technical demonstrations](docs/DEMONSTRATIONS.md)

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
| `docs/` | Engineering documentation, architecture diagrams and demonstrations |

## Installation and Engineering Documentation

- [Installation and execution guide](docs/INSTALLATION.md)
- [Verification and limitations](docs/VERIFICATION_AND_LIMITATIONS.md)
- [Technical demonstrations](docs/DEMONSTRATIONS.md)

## Project Status

The core navigation, safety supervision and fleet monitoring functionalities have been implemented and demonstrated in simulation. This version represents the completion of my planned simulation showcase and documentation.

NAVIX remains an engineering and learning project, not a production-ready or safety-certified autonomous vehicle. The verification and limitations document describes the scope of the demonstrated behaviour and areas requiring further validation.

## Final Note

For me, NAVIX is as much about the process of building an autonomous system as it is about the final result.

Understanding why something fails, investigating unexpected behaviour, making architectural decisions and learning how different technologies interact have been some of the most valuable aspects of this project.
