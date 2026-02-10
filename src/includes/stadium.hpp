#pragma once

#include "../lib/swarm.hpp"
#include "drone.hpp"
#include "objective.hpp"
#include "selector.hpp"
#include "smoke.hpp"
#include <SFML/Graphics/Rect.hpp>
#include <SFML/System/Vector2.hpp>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <vector>
struct Stadium {
  struct Iteration {
    float time = 0.f;
    float best_fitness = 0.f;
    uint32_t best_unit = 0;
    void reset() {
      time = 0.f;
      best_fitness = 0.f;
      best_unit = 0;
    }
  };

  uint32_t population_size;
  Selector<Drone> selector;

  uint32_t targets_count;
  std::vector<sf::Vector2f> targets;
  std::vector<Objective> objectives;

  sf::Vector2f area_size;
  Iteration current_iteration;
  swarm::Swarm swarm;
  float max_iteration_time;

  void initializeTargets() {
    const float border = 200.f;

    // start initializing the targets from index 1 because index 0 is the spawn point
    for (uint32_t i = 1; i < targets_count; ++i) {
      targets[i] = sf::Vector2f(border + getRandUnder(area_size.x - 2.f * border),
                                border + getRandUnder(area_size.y - 2.f * border));
    }
  }

  void initializeDrones() {
    auto &drones = selector.getCurrentPopulation();
    uint32_t i = 0;
    for (Drone &d : drones) {
      d.index = i++;
      Objective &objective = objectives[d.index];
      d.position = 0.5f * area_size; // start by putting the drone at center

      // Reset physics of the drone
      d.velocity = {0.f, 0.f};
      d.angle = 0.f;
      d.angular_velocity = 0.f;
      d.fitness = 0.f;
      d.alive = true;

      objective.reset();
      objective.points = getLength(d.position - targets[1]); // we init points as distance from the first target;
    }
  }

  void updateDrone(uint64_t i, float dt) {
    Drone &d = selector.getCurrentPopulation()[i];
    if (!d.alive)
      return;

    // AI vision
    Objective &objective = objectives[d.index];
    // index 0 is drone's spawn location hence target is always index + 1th point
    uint32_t current_target_idx = (objective.target_id + 1) % targets_count;
    sf::Vector2f target_position = targets[current_target_idx];

    sf::Vector2f to_target = target_position - d.position;
    float distance = getLength(to_target);

    // normalize the inputs for neural network
    // approximate maximum allowed distance in our world in 1000 units.
    sf::Vector2f input_target = to_target / 1000.f;

    const std::vector<float> inputs = {input_target.x,       input_target.y,
                                       d.velocity.x * 0.01f, // scale velocity to prevent oversooting float values
                                       d.velocity.y * 0.01f, cos(d.angle),   sin(d.angle), d.angular_velocity};

    // execute neural network
    d.execute(inputs);
    d.update(dt);

    // check death
    const float tolerance = 50.f;
    sf::FloatRect bounds(sf::Vector2f(-tolerancem - tolerance), area_size + sf::Vector2f(tolerance * 2, tolerance * 2));
    if (!bounds.contains(d.position) || std::abs(d.angle) > PI) {
      d.alive = false;
    }

    // calculate fitness
    d.fitness += 0.1f;
    // give reward for getting close to the target
    float score_factor = std::pow(cos(d.angle), 2.f); // this gives higher reward for staying upright
    if (distance < 100.f) {
      d.fitness += (100.f - distance) * 0.01 * score_factor;
    }

    // did we reach the target?
    if (distance < 30.f) {
      d.fitness += 500.f;
      objective.target_id = (objective.target_id + 1); // now go to next target
      // Teleport back to center to prevent "orbiting" strategy cheats
      // (Optional, keeps learning clean)
      // d.position = 0.5f * area_size;
    }

    // keep track of the best performing unit
    if (d.fitness > current_iteration.best_fitness) {
      current_iteration.best_fitness = d.fitness;
      current_iteration.best_unit = d.index;
    }
  }

  void update(float dt) {
    const uint64_t population_size = selector.getCurrentPopulation().size();

    // update in parallel using threadpool
    auto group_update = swarm.execute([&](uint32_t thread_id, uint32_t max_thread) {
      const uint64_t thread_width = population_size / max_thread;
      for (uint64_t i = thread_id * thread_width; i < (thread_id + 1) * thread_width; ++i) {
        updateDrone(i, dt);
      }
    });

    group_update.waitExecutionDone();
    current_iteration.time += dt;
  }

  bool isDone() { return current_iteration.time > max_iteration_time; }

  void newIteration() {
    selector.nextGeneration();
    initializeDrones();
    current_iteration.reset();
  }

  Stadium(uint32_t population, sf::Vector2f size)
      : population_size(population), selector(population), targets_count(10), targets(targets_count),
        objectives(population), area_size(size), swarm(8), max_iteration_time(15.f) {

    targets[0] = 0.5f * area_size;
    initializeTargets();
    initializeDrones();
  }
};
