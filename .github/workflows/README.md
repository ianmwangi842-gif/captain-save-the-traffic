Welcome everybody to the new town saviour. I know you all are wondering what i mean but i have a solution to one of the biggest problems in our cities. Everyone travels for various reasons and the biggest headache is traffic congestions which in one way or another causes delays,frustrations and in other deadly times it leads to delays of emergency vehicles such as ambulances,fire trucks and police cars. We are in a digital world now and these last century problems should not be still giving us headaches. Here is a traffic simulator showing how it works in normal days,busy days, bad weather days and when there is emergency. This is a simulation showing how effective it is.


I used a realistic four way intersection similar to those on our roads and gave each direction its cardinal point. At a red light vehicles stop and form queues waiting for the light to turn green.It also prevents cars from colliding by making sure it does not give two sides the same green light.
It still has fixed time traffic control meaning each side has a predetermined time for red,yellow and green light disadvantaging time for congestions but ensuring safety and minimizing accidents. But green light duration depends on queue size thus the more the cars the longer it will be.
Weather also affects driving as it reduces visibility thus forcing drivers to drive slower thus will also affect green light duration time giving more time per vehicle compared to a normal day
Emergency vehicles have high priority in the system as it pauses all queues of that direction till the emergency vehicle passes. 
As a human, i know it is so tiring entering commands in a terminal in order to execute something so i put up a website for this where you can see as a simulation fixed or adaptive mode, weather conditions and how they affect and how the random seed is entered
I also included git and github to track changes and store it then docker so it can run on a container,kubernetes to run simulations using job and cronjob


 Project Structure

CaptainSaveTheTraffic/
│
├── .github/
│   └── workflows/
│       ├── ci.yml
│       └── ci-website.yml
│
├── main.c
├── traffic.h
├── signals.h
├── server.py
├── index.html
├── test.sh
├── test-web.sh
├── Dockerfile
├── Job.yaml
├── CronJob.yaml
├── README.md
└── .gitignore