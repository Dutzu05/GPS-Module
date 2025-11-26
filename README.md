# GPS-Module

Designed and implemented a compact GPS-based positioning module built around the NEO-6M receiver to deliver reliable real-time geolocation, velocity, and satellite tracking performance. The system parses NMEA data streams on the ESP32, applies basic filtering to remove jitter, and provides stable latitude/longitude output for downstream navigation tasks. The module is wired and coded for continuous, low-latency updates suitable for embedded robotics.

This GPS unit serves as the foundation for a miniature autonomous vehicle: future iterations will integrate IMU sensor fusion, dead-reckoning during GPS dropouts, obstacle-avoidance sensors, and waypoint-following algorithms. The module will ultimately feed a full navigation stack, enabling path planning, localization, and autonomous route execution on a small-scale robotic car platform.
