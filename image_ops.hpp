#ifndef IMAGE_OPS_HPP
#define IMAGE_OPS_HPP

#include <SFML/Graphics.hpp>
#include <vector>

namespace hopNet {
    class Picture{
        sf::Image image;
        std::vector<int> binary_pattern;
    };

int get_binary_value(unsigned int R, unsigned int G, unsigned int B);
std::vector<uint8_t> bl_resize(sf::Image image, unsigned int new_width,
                               unsigned int new_height);
std::vector<int> dataToPattern(const std::vector<uint8_t>& data);
std::vector<uint8_t> patternToData(const std::vector<int>& pattern);
}  // namespace hopNet

#endif