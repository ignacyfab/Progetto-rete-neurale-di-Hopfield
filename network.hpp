#include <SFML/Graphics.hpp>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <random>
#include <vector>

class Network {
private:
    std::vector<std::vector<double>> weights;

public:
    Network(size_t size);

    void train(const std::vector<int>& pattern);
    void addNoise(std::vector<int>& pattern, double fraction);
    void updateNeuron(std::vector<int>& pattern, size_t n_index) const;
    double energy(const std::vector<int>& pattern) const;

    std::vector<int> recall(const std::vector<int>& input_pattern, bool verbose = true) const;

    const std::vector<std::vector<double>>& getWeights() const { return weights; }
};