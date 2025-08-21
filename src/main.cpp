#include <iostream>
#include "Rock.hpp"
#include "Planet.hpp"
#include "Error.hpp"
#include <fstream>
#include <sstream>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <tuple>
#include <cmath>

void print_help()
{
    std::cout <<
        "USAGE\n"
        "    ./interstonar [--global | --local] CONFIG_FILE Px Py Pz Vx Vy Vz\n\n"
        "DESCRIPTION\n"
        "    --global Launch program in global scene mode. The CONFIG_FILE will describe a scene\n"
        "containing massive spherical moving bodies of which at least one is a goal.\n\n"
        "    --local  Launch program in local scene mode. The CONFIG_FILE will describe a scene\n"
        "containing massless motionless shapes.\n\n"
        "    Pi      Position coordinates of the rock\n\n"
        "    Vi      Velocity vector of the rock\n\n"
        "     CONFIG_FILE TOML configuration file describing a scene.\n";
}

struct Body {
    std::string name;
    double mass;
    double radius;
    double x, y, z;
    double vx, vy, vz;
    bool goal;
};

std::vector<Body> parse_bodies(const std::string& filename) {
    std::ifstream file(filename);
    if (!file)
        THROW_ERROR("Error: Cannot open config file " + filename);

    std::vector<Body> bodies;
    std::string line;
    Body current;
    bool in_body = false;

    auto extract_xyz = [](const std::string& line) -> std::tuple<double, double, double> {
        double x = 0, y = 0, z = 0;
        size_t px = line.find("x =");
        size_t py = line.find("y =");
        size_t pz = line.find("z =");
        if (px == std::string::npos || py == std::string::npos || pz == std::string::npos)
            THROW_ERROR("Malformed position/direction line in TOML");
        x = std::stod(line.substr(px + 3, line.find(',', px) - (px + 3)));
        y = std::stod(line.substr(py + 3, line.find(',', py) - (py + 3)));
        z = std::stod(line.substr(pz + 3, line.find('}', pz) - (pz + 3)));
        return {x, y, z};
    };

    while (std::getline(file, line)) {
        if (line.find("[[bodies]]") != std::string::npos) {
            if (in_body) bodies.push_back(current);
            current = Body();
            current.goal = false;
            in_body = true;
        } else if (line.find("name") != std::string::npos) {
            auto pos = line.find('=');
            current.name = line.substr(pos + 1);
            current.name.erase(std::remove(current.name.begin(), current.name.end(), '"'), current.name.end());
            current.name.erase(std::remove(current.name.begin(), current.name.end(), ' '), current.name.end());
        } else if (line.find("mass") != std::string::npos) {
            auto pos = line.find('=');
            current.mass = std::stod(line.substr(pos + 1));
        } else if (line.find("radius") != std::string::npos) {
            auto pos = line.find('=');
            current.radius = std::stod(line.substr(pos + 1));
        } else if (line.find("goal") != std::string::npos) {
            current.goal = (line.find("true") != std::string::npos);
        } else if (line.find("position") != std::string::npos) {
            auto xyz = extract_xyz(line);
            current.x = std::get<0>(xyz);
            current.y = std::get<1>(xyz);
            current.z = std::get<2>(xyz);
        } else if (line.find("direction") != std::string::npos) {
            auto xyz = extract_xyz(line);
            current.vx = std::get<0>(xyz);
            current.vy = std::get<1>(xyz);
            current.vz = std::get<2>(xyz);
        }
    }
    if (in_body) bodies.push_back(current);
    return bodies;
}

void run_simulation(const std::string& mode, const std::string& config_file,
                    double px, double py, double pz, double vx, double vy, double vz)
{
    if (mode != "--global")
        THROW_ERROR("Only --global mode is implemented in this version.");

    auto bodies = parse_bodies(config_file);
    if (bodies.empty())
        THROW_ERROR("No bodies found in config file.");

    // Find at least one goal
    bool has_goal = false;
    for (const auto& b : bodies)
        if (b.goal) has_goal = true;
    if (!has_goal)
        THROW_ERROR("No goal found in config file.");

    // Create planets
    std::vector<Planet> planets;
    std::string goal_name;
    for (const auto& b : bodies) {
        planets.emplace_back(b.name, b.mass, b.radius, b.x, b.y, b.z, b.vx, b.vy, b.vz);
        if (b.goal) goal_name = b.name;
    }

    Rock rock(px, py, pz, vx, vy, vz);

    const double deltaTime = 3600.0; // 1 hour in seconds
    const int max_steps = 24 * 365; // 1 year in hours
    const double G = 6.67430e-11; // gravitational constant

    for (int t = 1; t <= max_steps; ++t) {
        // Print position BEFORE updating velocity for the first step
        std::cout << "At time t = " << t << ": rock is ("
                  << std::fixed << std::setprecision(3)
                  << rock.getX() << ", "
                  << rock.getY() << ", "
                  << rock.getZ() << ")\n";

        // Check collision
        for (size_t i = 0; i < planets.size(); ++i) {
            if (rock.checkCollisionWithPlanet(planets[i])) {
                std::cout << "Collision between rock and " << planets[i].getName() << std::endl;
                if (planets[i].getName() == goal_name)
                    std::cout << "Mission success" << std::endl;
                else
                    std::cout << "Mission failure" << std::endl;
                return;
            }
        }

        // Compute gravity and update velocity, but only after the first move
        double ax = 0, ay = 0, az = 0;
        for (const auto& planet : planets) {
            double dx = planet.getX() - rock.getX();
            double dy = planet.getY() - rock.getY();
            double dz = planet.getZ() - rock.getZ();
            double dist_sq = dx*dx + dy*dy + dz*dz;
            double dist = std::sqrt(dist_sq);
            if (dist < 1e-3) continue;
            double a = G * planet.getMass() / dist_sq;
            ax += a * dx / dist;
            ay += a * dy / dist;
            az += a * dz / dist;
        }

        // For the first step, move with initial velocity only
        rock.move(deltaTime);

        // For all subsequent steps, update velocity before moving
        if (t > 1) {
            rock.vx += ax * deltaTime;
            rock.vy += ay * deltaTime;
            rock.vz += az * deltaTime;
        }

        // Update planets' positions
        for (auto& p : planets)
            p.updatePosition(deltaTime);
    }
    std::cout << "Mission failure" << std::endl;
}

int main(int argc, char **argv) {
    try {
        if (argc == 2 && std::string(argv[1]) == "--help") {
            print_help();
            return 0;
        }
        if (argc < 8) {
            THROW_ERROR("Error: Not enough arguments");
        }

        std::string mode = argv[1];
        std::string config_file = argv[2];

        double px = std::stod(argv[3]);
        double py = std::stod(argv[4]);
        double pz = std::stod(argv[5]);
        double vx = std::stod(argv[6]);
        double vy = std::stod(argv[7]);
        double vz = std::stod(argv[8]);

        run_simulation(mode, config_file, px, py, pz, vx, vy, vz);

    } catch (const std::exception &e) {
        THROW_ERROR(e.what());
    }
    return 0;
}
