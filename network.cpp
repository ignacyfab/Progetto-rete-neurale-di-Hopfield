#include "network.hpp"

#include <iostream>
#include <random>

namespace hopNet {

Network::Network(size_t size) : weights(size, std::vector<double>(size, 0.0)) {}

/* void Network::train(const std::vector<int>& pattern) {
  size_t N = pattern.size();
  for (size_t i = 0; i < N; i++) {
    for (size_t j = i + 1; j < N; j++) {
      weights[i][j] += pattern[i] * pattern[j] / static_cast<double>(N);
      weights[j][i] = weights[i][j];
    }
  }
}
*/

void Network::train(const std::vector<std::vector<int>>& patterns) {
  if (patterns.empty()) {
    return;
  }

  for (auto& row : weights) {
    std::fill(row.begin(), row.end(), 0.0);
  }

  size_t N = patterns[0].size();

  for (const auto& pattern : patterns) {
    for (size_t i = 0; i < N; i++) {
      for (size_t j = i + 1; j < N; j++) {
        double value = static_cast<double>(pattern[i]) *
                       static_cast<double>(pattern[j]) / static_cast<double>(N);
        weights[i][j] += value;
        weights[j][i] += value;
      }
    }
  }

  for (size_t i = 0; i < N; i++) {
    weights[i][i] = 0.0;
  }
}

void Network::addNoise(std::vector<int>& pattern, double fraction) {
  size_t N = pattern.size();
  size_t nFlip = static_cast<size_t>(fraction * N);

  for (size_t i = 0; i < nFlip; i++) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<size_t> dist{0, N - 1};

    pattern[dist(gen)] *= -1;
  }
}

void Network::updateNeuron(std::vector<int>& pattern, size_t n_index) const {
  double sum = 0.0;
  for (size_t i = 0; i < pattern.size(); i++) {
    if (i != n_index) sum += weights[n_index][i] * pattern[i];
  }
  pattern[n_index] = (sum >= 0.0) ? 1 : -1;
}

double Network::energy(const std::vector<int>& pattern) const {
  double E = 0.0;
  size_t N = pattern.size();
  for (size_t i = 0; i < N; i++) {
    for (size_t j = i + 1; j < N; j++) {
      E += weights[i][j] * pattern[i] * pattern[j];
    }
  }
  return -E;
}

std::vector<int> Network::recall(const std::vector<int>& input_pattern) const {
  std::vector<int> rec_pattern = input_pattern;
  bool changed = true;

  while (changed) {
    changed = false;
    for (size_t i = 0; i < rec_pattern.size(); i++) {
      int old_value = rec_pattern[i];
      updateNeuron(rec_pattern, i);
      if (rec_pattern[i] != old_value) changed = true;

      if (i % 1000 == 0)
        std::cout << "Energia = " << energy(rec_pattern) << "\n";
    }
  }

  std::cout << "Energia finale = " << energy(rec_pattern) << "\n";

  return rec_pattern;
}
}  // namespace hopNet