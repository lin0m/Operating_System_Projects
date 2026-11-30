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

<img src="https://raw.githubusercontent.com/lin0m/repository_assets/main//operating_system_projects/pepeos%20startup%20and%20close.jpeg" alt="demo of the Pepe OS custom commands: help, pepe, and exit" width="75%"><br>
*Pepe OS startup screen as well as Pepe OS runing the help and exit commands.*

<br>
<br>

<img src="https://raw.githubusercontent.com/lin0m/repository_assets/main/operating_system_projects/pepeos%20executing%20linux%20commands.jpeg" alt="demo of Pepe OS running linux commands" width="75%"><br>
*Pepe OS running regular linux commands.*

<br>
<br>

<img src="https://raw.githubusercontent.com/lin0m/repository_assets/main//operating_system_projects/pepeos%20custom%20command%20demo.gif" alt="demo of the Pepe OS custom command oppenheimer" width="60%"><br>
*Pepe OS running the oppenheimer command. Notice that the user is prompted to enter the password which is 4310, but it is not shown in the terminal, just like real linux commands.*

<br>
<br>

Below I showcase my favorite command. The inception command creates a new shell called Dream OS inside the current shell. Inspired by the movie Inception, Dream OS has a seperate set of custom commands and also supports the full range of linux commands. The kick command is a reference to the movie, where dunking someone in water allows them to exit one dream and return to the dream one layer up.

<br>
<br>

<img src="https://raw.githubusercontent.com/lin0m/repository_assets/main//operating_system_projects/dreamos%20startup.jpeg" alt="demo of Dream OS starting up" width="75%"><br>
*Pepe OS running the inception command. Inspired by the movie Inception, it creates a shell within a shell.*

<br>
<br>

<img src="https://raw.githubusercontent.com/lin0m/repository_assets/main//operating_system_projects/dreamos%20custom%20commands.jpeg" alt="demo of Dream OS custom commands" width="75%"><br>
*Dream OS custom commands.*

<br>
<br>

## Multi-Level Feedback Queue Scheduler
This custom scheduler uses three queues: a high priority queue, a medium priority queue, and a low priority queue. The queues are implemented using linked lists. The scheduler performs round robin scheduling on the highest priority queue that contains a process; runing each process for x amount of time units. Each process' total run time and wait time is monitored. Once a process reaches the maximum wait time, it is promoted to a higher priority queue. Similarly, after a process reaches the maximum run time, it is demoted to a lower priority queue.

I'm really proud of the function that prints and visualizes each queue. Each process is printed as a rectangular cell. Each process' cell has its own color and contains the process ID number and process size inside. Furthermore, each cell has length proportional to the process' size. As the scheduler runs, the processes shrink and are moved from the front of the queue on the left to the back of the queue on the right. Many tireless hours went into getting the visualization just right.

<br>
<br>

<img src="https://raw.githubusercontent.com/lin0m/repository_assets/main//operating_system_projects/multi-level%20feedback%20queue%20screenshot%201.jpeg"
alt="A snapshot of the first 3 rounds of the scheduler " width="75%"><br>
*First 3 rounds of the multi-level feedback queue scheduler. The processes in the high priority queue are worked on.*

<br>
<br>

<img src="https://raw.githubusercontent.com/lin0m/repository_assets/main//operating_system_projects/multi-level%20feedback%20queue%20screenshot%202.jpeg"
alt="A snapshot of the next 3 rounds of the scheduler " width="75%"><br>
*Next 3 rounds of the multi-level feedback queue scheduler. Processes in the medium priority queue are promoted to high priority and the processes in the low priority queue are promoted to medium priority. One process in the high priority queue is demoted to medium priority.*

<br>
<br>

Only the first 6 rounds of the scheduler are shown since many more screenshots would be required until completion. For the curious, run the code yourself! Play around with the numbers in the main function and watch how the scheduler handles different scenarios!

<br>
<br>

## Producer-Consumer Simulation
In this simulation, producers and consumers fight for control of the same resource. Each producer and consumer is its own thread. At the start, the user is prompted to choose the number of producers, consumers, production rate, and consumption rate, meaning that multiple runs produce different results. Mutex locks are used to prevent resource contention. Lastly, producers enter the producer waitlist when the max stock is reached and consumers enter the consumer waitlist when there is no available stock. The screenshots below demonstrate how different producer and consumer configurations across different runs affect the simulation.

<br>
<br>

<img src="https://raw.githubusercontent.com/lin0m/repository_assets/main/operating_system_projects/consumers%20depleating%20stock.jpeg"
alt="Consumers depleting stock" width="75%"><br>
*Consumers depleting stock*

<br>
<br>

<img src="https://raw.githubusercontent.com/lin0m/repository_assets/main/operating_system_projects/consumers%20entering%20waitlist.jpeg"
alt="Consumers entering waitlist" width="75%"><br>
*Consumers entering waitlist*

<br>
<br>

<img src="https://raw.githubusercontent.com/lin0m/repository_assets/main/operating_system_projects/producers%20filling%20stock.jpeg"
alt="Producers filling stock" width="75%"><br>
*Producers filling stock*

<br>
<br>

<img src="https://raw.githubusercontent.com/lin0m/repository_assets/main/operating_system_projects/producers%20entering%20waitlist.jpeg"
alt="Producers entering waitlist" width="75%"><br>
*Producers entering waitlist*

<br>
<br>

<img src="https://raw.githubusercontent.com/lin0m/repository_assets/main/operating_system_projects/consumers%20leaving%20waitlist%20pt1.jpeg"
alt="Consumers leaving waitlist" width="75%"><br>
*Consumers leaving waitlist*

<br>
<br>

## Custom Driver
A custom character device kernel module and a custom user space application that uses the module. 

<br>
<br>

<img src="https://raw.githubusercontent.com/lin0m/repository_assets/main/operating_system_projects/linux%20driver%20mounting%20and%20unmounting.jpeg"
alt="Loading and unloading of the module" width="75%"><br>
*The linux kernel module is loaded. The device registration is verified and the assigned major device number is retrieved. A character device file is created using the major device number 240. Its permissions are modified to allow access from the user space. The module is then unloaded. The kernel log is read to verify the initialization and cleanup functions executed successfully.*

<br>
<br>

<img src="https://raw.githubusercontent.com/lin0m/repository_assets/main/operating_system_projects/writing%20and%20reading%20from%20driver.jpeg"
alt="User application writing and reading from driver" width="75%"><br>
*The user space application writing and then reading from the driver.*
