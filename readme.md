# Two-Sensor Quinary Trigger

## Description
A **Two-Sensor Quinary Trigger** is a triggering system that uses two independent sensors to detect and evaluate input conditions. It operates using a quinary (base-5) logic system, allowing each sensor to represent five distinct states (0–4).

## Key Features
- **Dual-Sensor Input:** Uses two separate sensors.
- **Quinary Logic:** Each sensor has five possible states (0–4).
- **Combined Evaluation:** Processes both sensor readings.
- **Multi-State Detection:** Supports multiple triggering conditions.


## Operating Principle
1. Sensor 1 measures and outputs a value between 0 and 4.
2. Sensor 2 independently measures and outputs a value between 0 and 4.
3. The trigger evaluates both values.

## State Representation

| State | Meaning |
|:---:|---|
| 0 | Lowest state |
| 1 | Low state |
| 2 | Medium state |
| 3 | High state |
| 4 | Highest state |

## Input Configuration

The system has 25 possible input combinations. The following table displays only the first 18 combinations:

| Option | Sensor 1 | Sensor 2 |
|:---:|:---:|:---:|
| 1 | 0 | 0 |
| 2 | 0 | 1 |
| 3 | 0 | 2 |
| 4 | 0 | 3 |
| 5 | 0 | 4 |
| 6 | 1 | 0 |
| 7 | 1 | 1 |
| 8 | 1 | 2 |
| 9 | 1 | 3 |
| 10 | 1 | 4 |
| 11 | 2 | 0 |
| 12 | 2 | 1 |
| 13 | 2 | 2 |
| 14 | 2 | 3 |
| 15 | 2 | 4 |
| 16 | 3 | 0 |
| 17 | 3 | 1 |
| 18 | 3 | 2 |

## Summary
The Two-Sensor Quinary Trigger combines two five-state sensor inputs into a single triggering mechanism. It supports 25 possible input combinations, of which the first 18 are listed above.

![Two-Sensor Quinary Trigger](assets/dual-photo.png)