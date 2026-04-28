/*
 * Xerxes Pi Docker Manager
 * ------------------------------------------------------------
 * Professional C++ backend prototype for managing approved
 * Docker containers using Docker Engine commands.
 *
 * Purpose:
 *   - Load approved container definitions from containers.json
 *   - Create, remove, restart, inspect, and monitor containers
 *   - Use labels to separate Xerxes-managed containers
 *   - Provide a clear backend foundation for a future web UI
 *
 * Requirement mapping:
 *   The Xerxes Pi requirements specify Docker Engine container
 *   management, JSON-defined applications, port bindings,
 *   restart policies, volumes, environment variables, and
 *   resource limits.
 */

#include <iostream>
#include <fstream>
#include <cstdlib>
#include <string>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

json loadConfig() {
    std::ifstream file("containers.json");

    if (!file.is_open()) {
        std::cerr << "Error: containers.json not found.\n";
        std::cerr << "Run this program from the project root folder.\n";
        std::exit(1);
    }

    json config;
    file >> config;
    return config;
}

int runCommand(const std::string& command) {
    std::cout << "\n----------------------------------------\n";
    std::cout << "Executing:\n" << command << "\n";
    std::cout << "----------------------------------------\n";

    int result = std::system(command.c_str());

    if (result == 0) {
        std::cout << "Command completed successfully.\n";
    } else {
        std::cout << "Command failed or returned non-zero status.\n";
    }

    return result;
}

json findApp(const json& config, const std::string& appId) {
    if (!config.contains("applications")) {
        return nullptr;
    }

    for (const auto& app : config["applications"]) {
        if (
            app.value("id", "") == appId &&
            app.value("enabled", false) &&
            app.value("approved", false)
        ) {
            return app;
        }
    }

    return nullptr;
}

void listApps(const json& config) {
    std::cout << "\nApproved Xerxes Pi Applications\n";
    std::cout << "========================================\n";

    for (const auto& app : config["applications"]) {
        std::cout << "ID: " << app.value("id", "unknown") << "\n";
        std::cout << "Name: " << app.value("displayName", "Unnamed") << "\n";
        std::cout << "Category: " << app.value("category", "Uncategorised") << "\n";
        std::cout << "Description: " << app.value("description", "No description") << "\n";

        if (app.contains("docker")) {
            std::cout << "Image: "
                      << app["docker"].value("image", "unknown")
                      << ":"
                      << app["docker"].value("tag", "latest")
                      << "\n";

            std::cout << "Container: "
                      << app["docker"].value("containerName", "unknown")
                      << "\n";
        }

        std::cout << "----------------------------------------\n";
    }
}

void createContainer(const json& app) {
    std::string appId = app.value("id", "unknown");
    std::string containerName = app["docker"].value("containerName", "");
    std::string image = app["docker"].value("image", "");
    std::string tag = app["docker"].value("tag", "latest");
    std::string restartPolicy = app["docker"].value("restartPolicy", "unless-stopped");

    std::string command = "docker run -d ";

    command += "--name " + containerName + " ";
    command += "--label project=xerxes-pi ";
    command += "--label managed-by=xerxes-admin ";
    command += "--label app=" + appId + " ";

    if (app.contains("ports")) {
        for (const auto& port : app["ports"]) {
            command += "-p "
                + std::to_string(port.value("hostPort", 0))
                + ":"
                + std::to_string(port.value("containerPort", 0))
                + "/"
                + port.value("protocol", "tcp")
                + " ";
        }
    }

    if (app.contains("volumes")) {
        for (const auto& volume : app["volumes"]) {
            command += "-v "
                + volume.value("hostPath", "")
                + ":"
                + volume.value("containerPath", "");

            if (volume.value("readOnly", false)) {
                command += ":ro";
            }

            command += " ";
        }
    }

    if (app.contains("environment")) {
        for (const auto& env : app["environment"]) {
            command += "-e "
                + env.value("key", "")
                + "="
                + env.value("value", "")
                + " ";
        }
    }

    if (app.contains("resources")) {
        command += "--memory "
            + app["resources"].value("memoryLimit", "256m")
            + " ";

        command += "--cpus "
            + app["resources"].value("cpuLimit", "0.50")
            + " ";
    }

    command += "--restart " + restartPolicy + " ";
    command += image + ":" + tag;

    runCommand(command);
}

void removeContainer(const json& app) {
    std::string name = app["docker"].value("containerName", "");
    runCommand("docker rm -f " + name);
}

void restartContainer(const json& app) {
    std::string name = app["docker"].value("containerName", "");
    runCommand("docker restart " + name);
}

void showLogs(const json& app) {
    std::string name = app["docker"].value("containerName", "");
    runCommand("docker logs --tail 50 " + name);
}

void showStatus() {
    runCommand("docker ps -a --filter label=project=xerxes-pi --format \"table {{.Names}}\\t{{.Image}}\\t{{.Status}}\\t{{.Ports}}\"");
}

void removeAllXerxesContainers() {
    runCommand("docker rm -f $(docker ps -aq --filter label=project=xerxes-pi) 2>/dev/null");
}

void printMenu() {
    std::cout << "\n=== Xerxes Pi Docker Manager ===\n";
    std::cout << "1. List approved apps\n";
    std::cout << "2. Create container\n";
    std::cout << "3. Remove container\n";
    std::cout << "4. Restart container\n";
    std::cout << "5. Show Xerxes container status\n";
    std::cout << "6. Show container logs\n";
    std::cout << "7. Remove all Xerxes containers\n";
    std::cout << "0. Exit\n";
    std::cout << "Choice: ";
}

int main() {
    json config = loadConfig();

    int choice;
    std::string appId;

    while (true) {
        printMenu();
        std::cin >> choice;

        if (choice == 0) {
            std::cout << "Exiting Xerxes Pi Docker Manager.\n";
            break;
        }

        if (choice == 1) {
            listApps(config);
            continue;
        }

        if (choice == 5) {
            showStatus();
            continue;
        }

        if (choice == 7) {
            removeAllXerxesContainers();
            continue;
        }

        std::cout << "Enter app ID: ";
        std::cin >> appId;

        json app = findApp(config, appId);

        if (app.is_null()) {
            std::cout << "Application not found, disabled, or not approved.\n";
            continue;
        }

        if (choice == 2) {
            createContainer(app);
        } else if (choice == 3) {
            removeContainer(app);
        } else if (choice == 4) {
            restartContainer(app);
        } else if (choice == 6) {
            showLogs(app);
        } else {
            std::cout << "Invalid option.\n";
        }
    }

    return 0;
}
