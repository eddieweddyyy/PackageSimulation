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
> This is a virtual package delivery simulation. You choose the location and destination of the package, and a drone will fly to pick it up and make a delivery if and only if a minion does not come to steal it first. The drone has a certain amount of time to reach the package before a helicopter comes in and picks it up for delivery instead.   

* [Docker](https://hub.docker.com/r/pr0pus/drone_sim)
> To run, please execute these commands:
1. Pull the image: docker pull pr0pus/drone_sim 
2. Run the image with Docker: docker run --rm -it -p 8081:8081 pr0pus/drone_sim
>  To access the simulation, go to the [Virtual Simulation link](http://localhost:8081)

* UML
    > ![UML Picture](docs/UML.png)

* Youtube Video Presentation
    >
    
### Getting Started
---
> 

### Features Overview
---
>

#### Thieving Minion Feature
* Overview
    > This features a minion which attempts to steal packages before they can be picked up and delivered. Before the package is scheduled for delivery, it is walking around in random directions. Once it is, then it will make an attempt to steal it. 
* Significance
    > Minions can be typically associated with collaboration and friendliness. Instead, our minions are mischievous and aim to cause nothing but chaos and frustration. We could have chosen a stereotypical 'burglar' rather than a yellow minion, but we decided that it was too cliche.
* Integration
    > This feature adds a touch of excitement and competition as well as a small time constraint. Regarding excitement, seeing a minion pop up on screen and race against a drone and helicopter to steal a package is strange and unexpected. It's faster than the drone and slower than the helicopter. 
* Design Pattern Choice
    > Observer 
* Instructions
    >
    
#### Helicopter Feature
* Overview
    > This features a helicopter which initially flies around at random before a package is scheduled a delivery. Once it is scheduled, the helicopter will wait until the drone runs out of time to pick up the package before attempting to reach it in the timeframe as well. It is still at risk of the package being stolen before it's reached.  
* Significance
    > The addition of the helicopter feature is intented to introduce a time constraint to the simulation. We wanted to be realistic in thinking that people get impatient waiting for their packages to be delivered. 
* Integration
    >
* Design Pattern Choice
    > Observer
* Instructions
    >