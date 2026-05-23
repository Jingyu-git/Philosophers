*This project has been created as part of the 42 curriculum by jingywu.*

# philo

## Description

This project is an implementation of the classic Dining Philosophers Problem, a well-known computer science problem introduced by Edsger Dijkstra to illustrate synchronization issues in concurrent programming.
A certain number of philosophers sit around a circular table. There is one fork between each pair of adjacent philosophers. A philosopher can only eat if they hold both the fork to their left and the fork to their right. After eating, they put down both forks and start sleeping. Once they finish sleeping, they start thinking again. The simulation stops when a philosopher dies of starvation, or when every philosopher has eaten the required number of times.
The goal of this project is to learn how to work with threads, mutexes, and concurrent execution while avoiding race conditions and deadlocks.
Rules

Each philosopher is a thread.

Each fork is protected by a mutex.

Philosophers must not die of starvation if the timing allows it.

The death of a philosopher must be reported no later than 10ms after it actually occurs.

No data races are allowed.


## Instructions

The program takes the following arguments:

./philo number_of_philosophers time_to_die time_to_eat time_to_sleep [number_of_times_each_philosopher_must_eat]

Output format
Each state change is printed in the following format:

timestamp_in_ms philosopher_id action

Possible actions:

has taken a fork
is eating
is sleeping
is thinking
died

## Execution

### Compilation

```bash
make
```

### Usage

```bash
./philo <number_of_philosophers> <time_to_die> <time_to_eat> <time_to_sleep> [number_of_times_each_philosopher_must_eat]
```

### Examples

Philosophers survive — everyone eats 10 times:
```bash
./philo 5 800 200 200 10
```

One philosopher — dies after `time_to_die`:
```bash
./philo 1 800 200 200
```

Philosopher dies — timing too tight to sustain all:
```bash
./philo 4 310 200 100
```

Simulation ends when all philosophers have eaten enough:
```bash
./philo 5 610 200 200 10
```


## Resources

https://medium.com/@ruinadd/philosophers-42-guide-the-dining-philosophers-problem-893a24bc0fe2

AI tools were used as a support to understand concurrency concepts and to help debug some issues.