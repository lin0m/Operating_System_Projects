## Operating System Projects

This repository contains the projects from my operating systems class.

| Project | Description |
| ---- | --- |
| custom shell | A custom shell that runs both custom commands and original linux commands using execvp(). The project showcases the use of multiple processes using fork(). |
| multi-level feedback queue scheduler | A custom scheduler with three queues of different priority. Features process promotion and demotion based on maximum wait time and maximum run time. |
| producer-consumer simulation | An interactive simulation featuring multiple producer and consumer threads fighting for resources. The project showcases multi-threading and mutex locks. |
| custom driver | A custom kernel module and user application pair. The module is mounted and then used by the user space application. |

## Custom Shell
Pepe OS features 5 original custom commands as well as one overwritten command for a total of 6 custom commands.

| Command | Description |
| ---- | --- |
| help | Prints a list of all custom commands and their description. |
| froggy | A command that overwrites the linux man command. |
| pepe | Prints a ASCI picture of pepe the frog. |
| oppenheimer | A fancier version of the exit command. First gets a password from the user without showing the password on the screen; the same way real linux commands do. If the password is correct, it proceeds to exit the shell in an explosive way. |
| inception | This command suspends Pepe OS and starts Dream OS. Dream OS is actually a second shell with its own custom commands inspired by the movie Inception (since it's a shell runing inside another shell). |
| exit | Exits the custom shell. |

<br>

<img src="https://raw.githubusercontent.com/lin0m/repository_assets/main//operating_system_projects/pepeos%20startup%20and%20close.png" alt="demo of the Pepe OS custom commands: help, pepe, and exit" width="75%"><br>
*The screenshot above demonstrates the startup screen when launching Pepe OS as well as the help and exit commands.*

<br>
<br>

<img src="https://raw.githubusercontent.com/lin0m/repository_assets/main/operating_system_projects/pepeos%20executing%20linux%20commands.png" alt="demo of Pepe OS running linux commands" width="75%"><br>
*The screenshot above demonstrates Pepe OS running regular linux commands.*

<br>
<br>

<img src="https://raw.githubusercontent.com/lin0m/repository_assets/main//operating_system_projects/pepeos%20custom%20command%20demo.gif" alt="demo of the Pepe OS custom command oppenheimer" width="60%"><br>
*The gif above demonstrates Pepe OS running the oppenheimer command. Notice that the user is prompted to enter the password which is 4310, but it is not shown in the terminal, just like real linux commands.*

<br>
<br>

The screenshots below showcase my favorite command. The inception command creates an entirely new shell called Dream OS. This shell comes with its own seperate set of custom commands. Granted, most of the custom commands are just a custom message letting the user know that they can't run the commands from Pepe OS. The only original command is the kick command which exits Dream OS and returns the user to Pepe OS. The kick command is a reference to the movie inception where dunking someone in water allows them to exit one dream and return to the dream on layer up. Dream OS also supports the full range of linux commands.

<br>
<br>

<img src="https://raw.githubusercontent.com/lin0m/repository_assets/main//operating_system_projects/dreamos%20startup.png" alt="demo of Dream OS starting up" width="75%"><br>
*The screenshot above demonstrates Pepe OS running the inception command. Inspired by the movie Inception, this command starts up a new shell (Dream OS) inside Pepe OS. A shell within a shell.*

<br>
<br>

<img src="https://raw.githubusercontent.com/lin0m/repository_assets/main//operating_system_projects/dreamos%20custom%20commands.png" alt="demo of Dream OS custom commands" width="75%"><br>
*The screenshot above demonstrates Dream OS custom commands.*

<br>
<br>

## Multi-Level Feedback Queue Scheduler
This custom scheduler uses three queues: a high priority queue, a medium priority queue, and a low priority queue. The queues are implemented using linked lists. The scheduler performs round robin scheduling on the highest priority queue that contains a process; runing each process for x amount of time units. The struct for each process keeps track of the process' total run time and wait time. After a process reaches the maximum wait time, it is promoted to a higher priority queue. Similarly, after a process reaches the maximum run time, it is demoted to a lower priority queue.

I'm really proud of the function that prints and visualizes each queue. Each process is printed as a rectangular cell. Each process' cell has its own color and contains the process ID number and process size inside. Furthermore, each cell has length proportional to the process' size. As the scheduler runs, the processes shrink and are moved from the front of the queue on the left to the back of the queue on the right. Many tireless hours went into getting the visualization just right.

<br>
<br>

<img src="https://raw.githubusercontent.com/lin0m/repository_assets/main//operating_system_projects/multi-level%20feedback%20queue%20screenshot%201.png"
alt="A snapshot of the first 3 rounds of the scheduler " width="75%"><br>
*A snapshot of the first 3 rounds of the multi-level feedback queue scheduler. In the first 3 rounds, only the 2 processes in the high priority queue are worked on.*

<br>
<br>

<img src="https://raw.githubusercontent.com/lin0m/repository_assets/main//operating_system_projects/multi-level%20feedback%20queue%20screenshot%202.png"
alt="A snapshot of the next 3 rounds of the scheduler " width="75%"><br>
*A snapshot of the next 3 rounds of the multi-level feedback queue scheduler. The processes in the medium priority queue are promoted to high priority and the processes in the low priority queue are promoted to medium priority. One process in the high priority queue is demoted to medium priority.*

<br>
<br>

Only the first 6 rounds of the scheduler are shown since many more screenshots would be required until completion. For the curious, run the code yourself! Play around with the numbers in the main function and watch how the scheduler handles different scenarios!

<br>
<br>

## Producer-Consumer Simulation

## Custom Driver
