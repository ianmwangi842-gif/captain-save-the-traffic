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

To achieve this, I used different technologies.
C Language->to develop the traffic simulation and for calculations,traffic lights and much more
Python->To connect the simulation to the website and receive commands from user,running it in C then returning the results.
HTML,CSS,JAVASCRIPT->For page structure,appearance and allowing users to access settings and request results respectively.
Git and Github->To track changes and store my project
Docker->Packaging my application and its dependencies into a container to make it easy to run on any environment
Kubernetes->To manage the execution of the simulation
Job->Running the simulation once
CronJob->Scheduling simulations automatically
Github actions->Incase i push anything it automaticallycompiles the c program and runs it then builds a docker image
.gitignore->Prevents unnecessary files from being included in git commits


## 6. How to Run the Project

### Requirements

Before running the project, make sure you have the following installed:

- GCC – to compile and run the C program.
- Python 3 – to run the web server.
- Docker – to build and run the application inside a container.
- Kubernetes and kubectl – to manage the simulation using Jobs and CronJobs.
- Git – to download the project from GitHub.

### Downloading the Project

First, clone the repository from GitHub and enter the project folder:

```bash
git clone https://github.com/ianmwangi842-gif/captain-save-the-traffic.git
cd captain-save-the-traffic
```

### Running the C Simulation

Compile the C program using:

```bash
gcc -Wall -Wextra -std=c11 main.c -o traffic
```

The program accepts three inputs:

- **Mode:** `fixed` or `adaptive`
- **Weather:** `normal`, `rain` or `heavy_rain`
- **Seed:** A number used to generate repeatable random traffic patterns within the same environment.

For example:

```bash
./traffic fixed normal 42
./traffic adaptive rain 42
```

The program will run the simulation and display the traffic results.

### Running the Website

Start the Python server:

```bash
python3 server.py
```

On Windows, you may need to use:

```bash
python server.py
```

Open a browser and visit:

```text
http://localhost:8000
```

The website allows users to select the traffic control mode, weather condition and random seed before starting a simulation.

### Running the Tests

The project contains two test scripts:

```bash
bash test.sh
bash test-web.sh
```

The first checks the C simulation, while the second checks whether the website and its connection to the simulation are working.

### Running with Docker

Build the Docker image:

```bash
docker build -t captain-save-the-traffic .
```

Run the default simulation:

```bash
docker run --rm captain-save-the-traffic
```

You can also provide different inputs:

```bash
docker run --rm captain-save-the-traffic adaptive rain 42
```

### Running with Kubernetes

Make sure your Kubernetes cluster is running and that the Docker image is available to it. For the Minikube setup used during development, the image can be loaded using:

```bash
minikube image load captain-save-the-traffic:latest
```

Apply the Kubernetes Job:

```bash
kubectl apply -f Job.yaml
```

Check its status:

```bash
kubectl get jobs
```

View the simulation output:

```bash
kubectl logs job/traffic-simulation-job
```

To apply the CronJob:

```bash
kubectl apply -f CronJob.yaml
```

Check the scheduled task:

```bash
kubectl get cronjobs
```

The Job runs the simulation once, while the CronJob schedules it to run automatically at the configured intervals.

## 7. Testing and Results

Testing was carried out to check whether the different parts of the project work as expected.

The C simulation was tested using different traffic control modes and weather conditions. This included fixed mode, adaptive mode, normal weather, rain and heavy rain. Invalid inputs were also tested to check whether the program handles incorrect commands.

The website was tested to confirm that it loads correctly, accepts user settings and sends the selected options to the Python server. The server then runs the C program and returns the simulation results to the website.

Docker was tested by building the image and running the simulation inside the container. Kubernetes was also tested by applying the Job and CronJob configurations and checking that the tasks could execute.

The project also uses GitHub Actions to automate checks whenever changes are pushed to the GitHub repository. This helps identify problems before considering the project complete.

## 8. Limitations and Possible Improvements

Although the project demonstrates how traffic signals can be controlled using different approaches, it has some limitations.

- The project is a computer simulation and does not control actual traffic lights on roads.
- Traffic arrivals are generated randomly, so they do not represent every real-life traffic situation.
- The simulation uses a simplified road intersection with four directions.
- Weather conditions are represented through different vehicle departure capacities rather than a complete real-world weather model.
- The emergency vehicle scenario is simplified and does not represent every type of emergency response situation.
- The results depend on the selected inputs and random seed.

In the future, the project could be improved by introducing more realistic traffic patterns, adding pedestrian crossings, simulating multiple intersections and improving the emergency vehicle system. It could also use real traffic data to make the simulation closer to actual road conditions.

## 9. Conclusion

Captain Save the Traffic demonstrates how programming can be used to explore traffic management problems. It compares fixed-time and adaptive traffic signal control and shows how queue sizes, weather conditions and emergency vehicles can affect traffic flow.

The project also brings together different technologies, including C, Python, HTML, CSS, JavaScript, GitHub, Docker and Kubernetes. Through this project, I was able to apply programming concepts while learning how to test, package, automate and run an application using different tools.

It is a simplified simulation, but it provides a foundation for exploring how smarter traffic control systems could help improve traffic flow in the future.

## 10. AI Assistance Disclosure

**AI Assistance Declaration**

Generative AI tools, including ChatGPT by OpenAI, were used during the development of this project as a support tool. AI assistance was used to help explain programming concepts, troubleshoot errors, discuss possible approaches and improve the organisation and wording of parts of the project documentation, including this README file.

The project implementation, testing, configuration and final decisions were reviewed and carried out by the student. AI-generated suggestions were checked and adapted to the actual project.

This disclosure is included to maintain transparency about the use of AI in accordance with academic integrity expectations. 
