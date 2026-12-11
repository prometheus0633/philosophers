*This project has been created as part of the 42 curriculum by obouchou.*

# Philosophers

A solution to the Dining Philosophers problem, a classic exercise in concurrency. Philosophers sit around a table, alternating between eating, sleeping and thinking. Each one needs two forks to eat, and there is only one fork between each pair of neighbours. The goal is that nobody starves, with no deadlocks and no data races.

## Two versions

| Folder | Model | Synchronisation |
| --- | --- | --- |
| `philo/` | each philosopher is a **thread** | one **mutex** per fork, plus mutexes for printing and shared state |
| `philo_bonus/` | each philosopher is a **process** | **semaphores**: one counting the forks, plus semaphores for printing and meals |

## Build

```bash
cd philo && make
cd philo_bonus && make
```

## Usage

```bash
./philo number_of_philosophers time_to_die time_to_eat time_to_sleep [meals_each]
```

Times are in milliseconds. The last argument is optional: if set, the simulation stops once every philosopher has eaten that many times.

```bash
./philo 5 800 200 200        # nobody should die
./philo 4 310 200 100        # a philosopher dies
./philo 5 800 200 200 7      # stops after everyone has eaten 7 times
./philo_bonus 5 800 200 200  # same simulation with processes and semaphores
```

Each event is printed with a timestamp:

```
0 1 has taken a fork
0 1 is eating
200 1 is sleeping
400 1 is thinking
```

## How it works

- A monitor checks whether any philosopher has gone longer than `time_to_die` without eating, and reports a death within 10 ms
- Even-numbered philosophers start slightly later than odd ones, so neighbours don't all reach for the same fork at once and no deadlock can form
- All shared data (last meal time, meal count, the "simulation over" flag) is protected by mutexes (or semaphores in the bonus), so threads never read and write it at the same time
- Input is validated: 1 to 200 philosophers, and times of at least 60 ms

## What I learned

- Threads vs processes, and mutexes vs semaphores
- Deadlocks, starvation and data races, and how to prevent each one
- Precise timing with `gettimeofday` and short `usleep` loops
