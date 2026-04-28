#!/bin/bash

# Xerxes Nginx Quick Start Script
# This script runs the nginx container manually (fallback outside C++ system)

docker run -d \
  --name xerxes-nginx \
  -p 8080:80 \
  -v "$(pwd)/data/nginx/html:/usr/share/nginx/html:ro" \
  --restart unless-stopped \
  nginx:latest
