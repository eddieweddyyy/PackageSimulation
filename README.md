## Team-001-31

### Members 
---
* Gustavo Sakamoto de Toledo 
    * detol001
* Anna Arntsen
    * arnts071
* Edward Jang
    * zhan8168
* Samantha Gause
    * gause030

### Project Overview
---
> This is a virtual package delivery simulation. You can choose the location and destination of the package, and a drone will fly to pick it up and make the delivery. It has a certain amount of time to reach the package before a helicopter picks it up instead. There is a catch, though: thieving minions. If the drone or helicopter do not reach the package fast enough, there is a chance that a minion will reach it first and steal it.

* [Docker](https://hub.docker.com/r/eddieweddyyy/team-001-31)
   > This is the link to our Docker repository where you can run the simulation.

* UML
    > ![UML Diagram Picture](docs/UML.png)

* ![Youtube Video Presentation](https://youtu.be/ZtcyuRhL0wI)
    >
    
### Getting Started
---
> To run, please execute these commands:
1. Pull the image: docker pull eddieweddyyy/team-001-31
2. Build the image: docker build -t eddieweddyyy/team-001-31 .
3. Run the image with Docker: docker run --rm -it -p 8081:8081 eddieweddyyy/team-001-31
>  To access the simulation, go to the [Virtual Simulation link](http://localhost:8081)

### Features Overview
---
> We added two new features: thieving minions and a faster delivery service via helicopter. Before adding these, the simulation already had a few: a drone, a package, a system to schedule deliveries, humans, and robots. 

* Original Features
    - In the delivery system, you will be able to click twice on the displayed map to (1) select the pickup destination (2) delivery destination. From there, you can choose which pathfinding algorithm the drone will follow in order to pick up and drop off the package to the robot. There are buttons in the bottom left corner, one to officially schedule the delivery, and two for spawning humans and minions, respectively. 
    - The 'spawn humans' button has no effect on the simulation other than a human existing in the simulation, but be careful not to spawn too many of either, as they will make the simulation very slow and might crash. 
    - When the drone delivers the package to the robot, it will celebrate differently according to which pathfinding algorithm was chosen: Astar = jump, DFS = spin & jump, BFS  = spin twice, and Dijkstra = jump & spin. 
    - While no packages are scheduled for delivery, the helicopter and human roam around the map at random. Destinations are generated randomly and helicopter follows the beeline path, human follows the AStar path. When the package is not delivered, the drone does not move. 
    - Note: if you'd like to see the paths, toggle the "show all routes" box in the simulation screen. 

#### NEW: Thieving Minion Feature
* Overview
    > This features a minion which attempts to steal packages before they can be picked up and delivered to its intended recipient. When the simulation loads, as well as before a package is scheduled for delivery, it is walking around in random directions. Once a package is scheduled, then it will make an attempt to steal it before a drone and/or a helicopter can pick it up. 
* Significance
    > Our minions are mischievous and aim to cause nothing but chaos and frustration to the robots in our simulation who only wish to have their packages delivered. We could have chosen a stereotypical 'burglar' rather than a yellow minion, but we decided that it was too cliche. This feature adds a touch of excitement and competition as well as a small time constraint. Regarding excitement, seeing a minion pop up on screen and race against a drone and helicopter to steal a package is strange and unexpected. It's faster than the drone and slower than the helicopter. 
* Design Pattern Choice & Integration
    > We decided to use the observer pattern for this feature because it made the most sense to us. When you schedule a delivery, the package notifies the minion that it is able to be picked up (the minion is observing the package). This will cause the minion to begin chasing the package, and once it's reached, it will pick up the package and start walking around with it.  
* Instructions
    > You do not need to do anything in order to see the thieving minion. It will appear automatically once the simulation starts. You cannot add more minions to the simulation like you can humans.  
    
#### NEW: Helicopter Feature
* Overview
    > This features a helicopter which initially flies around at random before a package is scheduled a delivery. When you schedule a delivery, the helicopter will wait until the drone runs out of time to retrieve the package before intervening and traveling to it. The package is still at risk of being stolen before it's reached, so the helicopter is also in a small time crunch to reach it. After delivery, it will return to moving around the map at random with the beeline pattern again.   
* Significance
    > The addition of the helicopter feature is intended to introduce a time constraint to the simulation. We wanted to be realistic in thinking that people (or robots) get impatient waiting for their packages to be delivered, so think of this as overnight Amazon shipping. 
* Design Pattern Choice & Integration
    > We decided to use the observer pattern for this feature because it made the most sense to us. When you schedule a delivery, it is the drone (and minion) first which travels to the package to deliver it. If that drone takes too long, it is then that the helicopter is notified to begin its trip to the package to pick it up. 
* Instructions
    > You do not need to do anything in order to see the helicopter. It will appear automatically once the simulation starts. If you would like to see the helicopter in action, you can set the pickup and delivery destinations far apart and see whether time runs out. 


#### Sprint Retrospective
* How did we organize our sprints?
    > At the beginning of our project, we decided to split our time into three large sprints, and did our best to categorize each task as something "skeletal" and "logistical" (like UML) to fit into the first sprint; "implementing" and "testing" for the second sprint, and finally the video and README creation/updates. As for task allocation, it was really an "up for grabs" system. We picked and chose what we thought would be possible to complete arugably individually (like this README file), but ultimately decided that working together as a group on all parts of the project helped us best complete our tasks as well as understand our program. 
* What went well?
    > Our group works very well together, and we prefer to work on one thing at a time together. When debugging and writing the program, at least two of us would work on it at a time, and would use the time spent together to discuss the idealized logic, how to structure each line of code (not literally but the logic of it, at least ), and most importantly, from where things inherit and adopt properties. Sometimes a couple of us would also work on the README or periodically fix the code to fit Google standards or write the Doxygen documentation.
* Any challenges? 
    > Implementing the observer-subject relationship was very difficult, especially when it came to figuring out how the logic of the notification would work relative to the package; movement for the minions and helicopters was annoyingly tedious because sometimes they would flip on their sides and it took forever to resolve that bug.
* Anything we'd like to change about the project or process in the future? 
    > We would love to have more drones spawn and have Gru be the destination minions would deliver packages to instead. 
