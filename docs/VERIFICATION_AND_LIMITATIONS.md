# Verification and engineering limitations

## Engineering objective

NAVIX was developed as part of my goal to transition from automotive software development into autonomous mobility, with the objective of understanding the underlying technologies, architecture and system integration challenges. Through this project, I explored ROS 2 and the Nav2 stack, with a particular focus on integrating Nav2 with a custom Ackermann-steered vehicle rather than a conventional differential-drive robot. The exploration also extended to sensor redundancy, fault supervision, operational continuity and remote vehicle monitoring.

## Demonstration evidence

The following results are based on development observations and recorded simulation demonstrations, not formal safety qualification or statistical testing.

| Scenario | Observed result | Evidence |
|---|---|---|
| Vehicle and urban environment | Vehicle, sensors and simulated city integrated | Video 01 |
| Steering and traction | Keyboard-driven vehicle motion and steering demonstrated | Video 02 |
| Unknown static obstruction | Navigation responds to obstacles introduced during a mission | Video 03 |
| Moving traffic | Successful overtaking reported during autonomous navigation | Video 04 |
| Monitoring | Live health, navigation and vehicle telemetry displayed | Video 05 |
| Primary communication fault | Secondary channel selected; navigation continues; primary restored | Video 06 |
| Dual communication fault | Protective stop and subsequent recovery demonstrated during development | Video 07 |

## Integration challenges and resolutions

| Challenge | Engineering response |
|---|---|
| Ackermann kinematics | Configured Smac Hybrid-A* with Reeds–Shepp search and a 1.05 m minimum turning radius; used Regulated Pure Pursuit for path tracking. Nav2 supports car-like robots, but its configuration must respect their nonholonomic constraints. |
| Steering and traction interfaces | Corrected joint ordering and used the Ackermann controller with a custom Twist-to-TwistStamped converter. |
| Obstacle costmaps | Diagnosed incorrectly nested observation-source parameters; corrected the obstacle-layer configuration so live scan observations contribute to the costmap. |
| Moving traffic | Explored scripted Gazebo traffic and tuned path-following behaviour after collision prediction and occupied-start planning failures. |
| Communication loss | Implemented a reception watchdog, channel selection, operational health states and protective zero-velocity commands. |
| Mission interruption | Stored the navigation goal and republished it after primary recovery when the previous mission was aborted. |
| Monitoring integration | Bridged ROS 2 messages to MQTT JSON, implemented browser telemetry freshness checks and simulation fault commands. |
| Workspace migration | Cleaned generated build directories, rebuilt the migrated workspace and smoke-tested the resulting system. |

## Known limitations and next validation steps

- The redundancy demonstration uses independently fault-injectable communication channels from a shared simulated LiDAR source. Independent physical sensors, coverage and common-cause failures are not validated.
- The secondary channel is evaluated on demand when the primary is unavailable; NORMAL does not establish continuous secondary-channel health.
- Protective stop and normal navigation share the controller reference interface. Exclusive stop authority and worst-case stopping distance require explicit verification.
- The watchdog uses wall-clock reception timing. Slow simulation or scheduling delays can trigger timeouts; intermittent dashboard telemetry loss was observed, but its root cause was not established.
- Goal recovery relies on navigation status and stored goal handling; multi-goal identity, empty status arrays and repeated recovery require further testing.
- Scripted traffic is not a physically validated traffic-agent model. Successful obstacle response in a scenario does not establish collision-free behaviour in all scenarios. Dedicated custom dynamic route replanning is outside the final scope; existing Nav2 planning and obstacle handling are used.
- Camera integration is demonstrated; camera-based object detection is not claimed as part of the final navigation pipeline.
- The dashboard monitors one vehicle and uses a local anonymous MQTT broker. Multi-vehicle coordination, network security and independence under broker failure are not validated.

## Further verification

Measure fault detection and switching latency, stopping distance, recovery success over repeated trials, and behaviour under intermittent/stale sensor messages. Test dashboard and broker failure independently of local vehicle supervision. Record simulation real-time factor alongside timing measurements. No quantitative results are claimed without measurements.

NAVIX is a simulation-based engineering demonstrator, not a certified functional-safety system or a production autonomous vehicle.
