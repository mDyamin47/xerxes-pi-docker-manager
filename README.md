Xerxes Pi Docker Manager
Overview

Xerxes Pi Docker Manager is a C++ backend tool that manages Docker containers using a structured JSON configuration.

It allows you to:

Create containers
Remove containers
Restart containers
View logs
Check container status

All containers are defined in containers.json, ensuring only approved applications can be executed.

xerxes-pi-docker-manager/
├── main.cpp
├── containers.json
├── README.md
├── xerxes
├── data/
│   └── nginx/
│       └── html/
├── logs/
└── scripts/

Requirements
Docker Desktop (running)
g++ (C++17)
Homebrew (macOS)
nlohmann/json

Install JSON library:
brew install nlohmann-json

Build

g++ main.cpp -o xerxes -std=c++17 -I/opt/homebrew/include

Run 
./xerxes

Usage

Menu:
1. List apps
2. Create container
3. Remove container
4. Restart container
5. Show status
6. Show logs
7. Remove all containers
0. Exit

Example

Create Nginx:
2
nginx
Check status:
5
Open in browser:
http://localhost:8080

containers.json

All applications are defined here.

Example:
{
  "id": "nginx",
  "docker": {
    "image": "nginx",
    "tag": "latest",
    "containerName": "xerxes-nginx"
  },
  "ports": [
    {
      "hostPort": 8080,
      "containerPort": 80
    }
  ]
}

Docker Example Command
docker run -d \
--name xerxes-nginx \
--label project=xerxes-pi \
--label managed-by=xerxes-admin \
--label app=nginx \
-p 8080:80 \
-v ./data/nginx/html:/usr/share/nginx/html:ro \
--memory 256m \
--cpus 0.50 \
--restart unless-stopped \
nginx:latest