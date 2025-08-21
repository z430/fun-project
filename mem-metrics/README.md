# model_mem_metrics

A lightweight C utility to monitor the Resident Set Size (RSS) memory usage of a given process ID (PID) on Linux systems. This can be particularly useful for Machine Learning Engineers to track the memory footprint of their Python/ML models during inference or training.

## Features

*   Monitors RSS (Resident Set Size) from `/proc/<pid>/status`.
*   Command-line interface.
*   Configurable polling interval.

## How to Build

1.  **Clone or download** this repository.
2.  **Navigate** to the project directory in your terminal.
3.  **Run `make`**:
    ```bash
    make
    ```
    This will compile the `main.c` file and create an executable named `model_mem_metrics`.

## How to Run

```bash
./model_mem_metrics <PID> [interval_seconds]