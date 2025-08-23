#include <SFML/Graphics.hpp>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <set>

#include "image_ops.hpp"
#include "network.hpp"

int main() {
  /*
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
    std::vector<uint8_t> data_resized = bl_resize(image, STD_WIDTH, STD_HEIGHT);
    std::vector<int> binary_pattern = dataToPattern(data_resized);
    patterns.push_back(binary_pattern);

    std::filesystem::path path(filename);
    std::string name_stem = path.stem().string();
    std::string parent = path.parent_path().string();

    sf::Image image_bl;
    image_bl.create(STD_WIDTH, STD_HEIGHT, data_resized.data());
    image_bl.saveToFile(parent + "/" + name_stem + "_bl.jpg");

    sf::Image image_bw;
    std::vector<uint8_t> data_bw = patternToData(binary_pattern);
    image_bw.create(STD_WIDTH, STD_HEIGHT, data_bw.data());
    image_bw.saveToFile(parent + "/" + name_stem + "_bw.jpg");
  }

  if (patterns.empty()) {
    std::cerr << "Nessuna immagine caricata! \n";
    return -1;
  }

  // Creo rete di Hopfield
  Network net(patterns[0].size());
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
  */

  // Parametri standard
  const int STD_WIDTH = 64;
  const int STD_HEIGHT = 64;
  const int SCALE = 10;

  hopNet::Network net(STD_WIDTH * STD_HEIGHT);

  std::ifstream file("weights.bin", std::ios::binary);
  if (!file) {
    std::cerr << "Errore apertura file pesi!\n";
    return 1;
  }

  auto& W = net.getWeights();
  for (auto& row : W)
    file.read(reinterpret_cast<char*>(row.data()),
              static_cast<std::streamsize>(row.size() * sizeof(double)));

  std::ifstream pfile("patterns.bin", std::ios::binary);
  if (!pfile) {
    std::cerr << "Errore: impossibile aprire patterns.bin per lettura\n";
    return 1;
  }

  size_t num_patterns;
  size_t pattern_size;
  pfile.read(reinterpret_cast<char*>(&num_patterns), sizeof(num_patterns));
  pfile.read(reinterpret_cast<char*>(&pattern_size), sizeof(pattern_size));

  std::vector<std::vector<int>> patterns(num_patterns,
                                         std::vector<int>(pattern_size));
  for (auto& pat : patterns) {
    pfile.read(reinterpret_cast<char*>(pat.data()),
               static_cast<std::streamsize>(pat.size() * sizeof(int)));
  }

  // Creo input con rumore
  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_int_distribution<size_t> dist(0, patterns.size() - 1);
  std::vector<int> input_pattern = patterns[dist(gen)];
  net.addNoise(input_pattern, 0.4);

  /*
  sf::Image input_image;
  std::vector<uint8_t> data_input = patternToData(input_pattern);
  input_image.create(STD_WIDTH, STD_HEIGHT, data_input.data());

  // Mostro immagine rumorosa
  sf::RenderWindow window1(sf::VideoMode(STD_WIDTH, STD_HEIGHT), "Input image");
  {
    sf::Texture texture1;
    texture1.loadFromImage(input_image);
    sf::Sprite sprite1(texture1);
    while (window1.isOpen()) {
      sf::Event event;
      while (window1.pollEvent(event))
        if (event.type == sf::Event::Closed)
          window1.close();

      window1.clear();
      window1.draw(sprite1);
      window1.display();
    }
    window1.close();
  }

  // Recall
  std::vector<int> rec_pattern = net.recall(input_pattern);

  sf::Image rec_image;
  std::vector<uint8_t> data_rec = patternToData(rec_pattern);
  rec_image.create(STD_WIDTH, STD_HEIGHT, data_rec.data());

  // Mostro immagine ricostruita
  sf::RenderWindow window2(sf::VideoMode(STD_WIDTH, STD_HEIGHT),
                           "Recognized image");
  {
    sf::Texture texture2;
    texture2.loadFromImage(rec_image);
    sf::Sprite sprite2(texture2);
    while (window2.isOpen()) {
      sf::Event event;
      while (window2.pollEvent(event))
        if (event.type == sf::Event::Closed)
          window2.close();
      window2.clear();
      window2.draw(sprite2);
      window2.display();
    }
    window2.close();
  }
*/
  sf::RenderWindow window(
      sf::VideoMode(STD_WIDTH * SCALE, STD_HEIGHT * SCALE + 50),
      "Hopfield Recall");
  sf::Texture texture;
  texture.create(STD_WIDTH, STD_HEIGHT);
  sf::Sprite sprite(texture);
  sprite.setScale(static_cast<float>(SCALE), static_cast<float>(SCALE));
  std::filesystem::path exeDir = std::filesystem::current_path();
  std::filesystem::path fontPath = exeDir / "arial.ttf";
  sf::Font font;
  if (!font.loadFromFile(fontPath.string())) {
    std::cerr << "Font non viene caricato!";
    return -1;
  }
  sf::Text energy_text("", font, 16);
  energy_text.setPosition(5, STD_HEIGHT + 5);
  energy_text.setFillColor(sf::Color::Red);
  bool changed = true;
  while (window.isOpen() && changed) {
    sf::Event event;
    while (window.pollEvent(event))
      if (event.type == sf::Event::Closed) window.close();
    changed = false;
    for (size_t i = 0; i < input_pattern.size(); i++) {
      int old_value = input_pattern[i];
      net.updateNeuron(input_pattern, i);
      if (input_pattern[i] != old_value) changed = true;
      if (i % 100 == 0) {
        auto data_input_pattern = hopNet::patternToData(input_pattern);
        texture.update(data_input_pattern.data());
        energy_text.setString("Energy: " +
                              std::to_string(net.energy(input_pattern)));
        window.clear();
        window.draw(sprite);
        window.draw(energy_text);
        window.display();
      }
    }
  }
  auto final_data = hopNet::patternToData(input_pattern);
  texture.update(final_data.data());
  energy_text.setString("Final Energy: " +
                        std::to_string(net.energy(input_pattern)));
  while (window.isOpen()) {
    sf::Event event;
    while (window.pollEvent(event))
      if (event.type == sf::Event::Closed) window.close();
    window.clear();
    window.draw(sprite);
    window.draw(energy_text);
    window.display();
  }
  window.close();
  return 0;
}