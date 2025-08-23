#include <SFML/Graphics.hpp>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <set>

#include "image_ops.hpp"
#include "network.hpp"

int main() {
  // Parametri standard
  const int STD_WIDTH = 64;
  const int STD_HEIGHT = 64;

  const std::string folder = "Images";
  std::set<std::string> extensions = {".bmp", ".png", ".tga", ".jpg",
                                      ".gif", ".psd", ".hdr", ".pic"};

  std::vector<std::string> filenames;

  for (const auto& dir_entry : std::filesystem::directory_iterator(folder)) {
    if (!dir_entry.is_regular_file()) continue;

    auto path = dir_entry.path();
    if (extensions.count(path.extension())) {
      filenames.push_back(path.string());
    }
  }

  std::vector<std::vector<int>> patterns;

  for (const auto& filename : filenames) {
    sf::Image image;
    if (!image.loadFromFile(filename)) {
      std::cerr << "Errore: impossibile aprire immagine " << filename << "\n";
      continue;
    }
    std::vector<uint8_t> data_resized = hopNet::bl_resize(image, STD_WIDTH, STD_HEIGHT);
    std::vector<int> binary_pattern = hopNet::dataToPattern(data_resized);
    patterns.push_back(binary_pattern);

    std::filesystem::path path(filename);
    std::string name_stem = path.stem().string();
    std::string parent = path.parent_path().string();

    sf::Image image_bl;
    image_bl.create(STD_WIDTH, STD_HEIGHT, data_resized.data());
    image_bl.saveToFile(parent + "/" + name_stem + "_bl.jpg");

    sf::Image image_bw;
    std::vector<uint8_t> data_bw = hopNet::patternToData(binary_pattern);
    image_bw.create(STD_WIDTH, STD_HEIGHT, data_bw.data());
    image_bw.saveToFile(parent + "/" + name_stem + "_bw.jpg");
  }

  if (patterns.empty()) {
    std::cerr << "Nessuna immagine caricata! \n";
    return -1;
  }

  std::ofstream pfile("patterns.bin", std::ios::binary);
  if (!pfile) {
    std::cerr << "Errore: impossibile aprire patterns.bin per scrittura\n";
    return 1;
  }

  size_t num_patterns = patterns.size();
  size_t pattern_size = patterns[0].size();

  // salvo quante righe e quante colonne
  pfile.write(reinterpret_cast<char*>(&num_patterns), sizeof(num_patterns));
  pfile.write(reinterpret_cast<char*>(&pattern_size), sizeof(pattern_size));

  // salvo ogni pattern uno dopo l’altro
  for (const auto& pat : patterns) {
    pfile.write(reinterpret_cast<const char*>(pat.data()),
                static_cast<std::streamsize>(pat.size() * sizeof(int)));
  }

  // Creo rete di Hopfield
  hopNet::Network net(patterns[0].size());
  net.train(patterns);

  // Salvo pesi su file
  std::ofstream file("weights.bin", std::ios::binary);
  if (!file) {
    std::cerr << "Errore apertura file pesi!\n";
    return 1;
  }
  for (const auto& row : net.getWeights())
    file.write(reinterpret_cast<const char*>(row.data()),
               static_cast<std::streamsize>(row.size() * sizeof(double)));
}
