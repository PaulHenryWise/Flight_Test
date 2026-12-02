# Flight_Test
Real-Time Flight Telemetry Simulator

A C-based flight telemetry simulation and processing system designed to generate, process, and analyze simulated aircraft sensor data using multithreading and concurrent programming.

Project Overview

The Real-Time Flight Telemetry Simulator models an aircraft generating sensor readings in real time. The system uses a multithreaded producer-consumer architecture to generate, queue, validate, and process telemetry data.

The goal is to demonstrate systems programming, concurrency, thread synchronization, data processing, and real-time data visualization.

Note: This is an educational simulation and is not intended for actual aircraft control or safety-critical use.

Features

Implemented / In Development

Telemetry Generation: Generates simulated aircraft measurements, including altitude, airspeed, heading, engine temperature, fuel level, and vertical speed.

Multithreading: Uses separate producer and consumer threads to generate and process telemetry independently.

Thread-Safe Queue: Implements a bounded circular FIFO queue to manage telemetry readings.

Thread Synchronization: Uses Windows Critical Sections and Condition Variables to protect shared data and coordinate threads.

Data Validation: Checks telemetry readings against configured simulation limits.

Anomaly Detection: Identifies unusual readings using rule-based thresholds.

Processing Statistics: Tracks valid readings, rejected readings, and detected anomalies.

System Architecture

The system follows a Producer-Consumer architecture:

Producer Thread: Generates simulated aircraft telemetry.

Telemetry Queue: Temporarily stores readings in a thread-safe circular queue.

Consumer Thread: Retrieves telemetry from the queue.

Processing Engine: Validates readings and identifies anomalies.

Technologies Used

Languages: C

Concurrency: Windows API, Multithreading

Synchronization: Critical Sections, Condition Variables

Data Structures: Circular Queue, FIFO

Compiler: GCC

Version Control: Git and GitHub

Project Structure

Flight_Test/
│
├── Simulator/
│   ├── main.c
│   ├── sensor.c
│   ├── sensor.h
│   ├── queue.c
│   ├── queue.h
│   ├── processor.c
│   └── processor.h
│
├── README.md
└── .gitignore

Getting Started

Prerequisites

Windows 10 or later

GCC compiler

MSYS2 (recommended for GCC installation)

Git

Compilation

Navigate to the Simulator directory:

cd Simulator

Compile the project:

gcc main.c sensor.c queue.c processor.c -o flight_sim.exe -lm

Running the Simulator

.\flight_sim.exe

The simulator generates telemetry readings, processes them through the producer-consumer queue, and reports processing results.

Future Development

Planned improvements include:

High-resolution performance monitoring and throughput benchmarking.

Python FastAPI backend for receiving and exposing telemetry.

PostgreSQL database for storing telemetry history and anomalies.

React dashboard for real-time aircraft monitoring.

Live telemetry charts, aircraft gauges, and alert notifications.

Automated unit and integration testing.

Disclaimer

This project is intended for educational and software engineering demonstration purposes only. It does not implement certified aircraft systems or provide real-world flight safety functionality.