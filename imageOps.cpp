#include "imageOps.hpp"
#include <cmath>

int get_binary_value(unsigned int R, unsigned int G, unsigned int B) {
    return ((R + G + B) / 3 < 127) ? -1 : 1;
}

std::vector<uint8_t> bl_resize(sf::Image image, unsigned int new_width, unsigned int new_height) {
    std::vector<uint8_t> data_resized;
    unsigned int original_width = image.getSize().x;
    unsigned int original_height = image.getSize().y;

    double width_scale_factor = original_width / static_cast<double>(new_width);
    double height_scale_factor = original_height / static_cast<double>(new_height);

    for (unsigned int i = 0; i < new_height; i++) {
        for (unsigned int j = 0; j < new_width; j++) {
            double x = i * height_scale_factor;
            double y = j * width_scale_factor;

            unsigned int xi = std::min(static_cast<unsigned int>(x), original_height - 1);
            unsigned int yi = std::min(static_cast<unsigned int>(y), original_width - 1);

            sf::Color c = image.getPixel(yi, xi);

            data_resized.push_back(c.r);
            data_resized.push_back(c.g);
            data_resized.push_back(c.b);
            data_resized.push_back(c.a);
        }
    }

    return data_resized;
}

std::vector<int> dataToPattern(const std::vector<uint8_t>& data) {
    std::vector<int> pattern;
    for (size_t i = 0; i < data.size(); i += 4) {
        unsigned int R = data[i];
        unsigned int G = data[i + 1];
        unsigned int B = data[i + 2];
        pattern.push_back(get_binary_value(R, G, B));
    }
    return pattern;
}

std::vector<uint8_t> patternToData(const std::vector<int>& pattern) {
    std::vector<uint8_t> data;
    for (int value : pattern) {
        uint8_t colour = (value == 1) ? 255 : 0;
        data.push_back(colour);
        data.push_back(colour);
        data.push_back(colour);
        data.push_back(255);
    }
    return data;
}