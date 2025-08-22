#include <SFML/Graphics.hpp>
#include <fstream>
#include <iostream>

#include "imageOps.hpp"
#include "network.hpp"

int main() {
  // Parametri standard
  const int STD_WIDTH = 64;
  const int STD_HEIGHT = 64;

  // Carico immagine
  sf::Image image;
  if (!image.loadFromFile("Images/orecchino.jpg")) {
    std::cerr << "Errore: impossibile aprire immagine!\n";
    return -1;
  }

  // Resize e conversione in pattern binario
  std::vector<uint8_t> data_resized = bl_resize(image, STD_WIDTH, STD_HEIGHT);
  std::vector<int> binary_pattern = imageToBinaryPattern(data_resized);

  // Creo rete di Hopfield
  Network net(binary_pattern.size());
  net.train(binary_pattern);

  // Salvo pesi su file
  std::ofstream file("weights.bin", std::ios::binary);
  if (!file) {
    std::cerr << "Errore apertura file pesi!\n";
    return 1;
  }
  for (const auto& row : net.getWeights())
    file.write(reinterpret_cast<const char*>(row.data()),
               row.size() * sizeof(double));

  // Creo immagine ridimensionata (a colori)
  sf::Image image_bl;
  image_bl.create(STD_WIDTH, STD_HEIGHT, data_resized.data());
  image_bl.saveToFile("Images/orecchino_bl.jpg");

  // Creo immagine binaria originale
  sf::Image image_bw;
  std::vector<uint8_t> data_bw = binaryPatternToImage(binary_pattern);
  image_bw.create(STD_WIDTH, STD_HEIGHT, data_bw.data());
  image_bw.saveToFile("Images/orecchino_bw.jpg");

  // Creo input con rumore
  std::vector<int> input_pattern = binary_pattern;
  net.addNoise(input_pattern, 0.2);

  sf::Image input_image;
  std::vector<uint8_t> data_input = binaryPatternToImage(input_pattern);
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
        if (event.type == sf::Event::Closed) window1.close();

      window1.clear();
      window1.draw(sprite1);
      window1.display();
    }
    window1.close();
  }

  // Recall
  std::vector<int> rec_pattern = net.recall(input_pattern);

  sf::Image rec_image;
  std::vector<uint8_t> data_rec = binaryPatternToImage(rec_pattern);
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
        if (event.type == sf::Event::Closed) window2.close();
      window2.clear();
      window2.draw(sprite2);
      window2.display();
    }
    window2.close();
  }

  return 0;
}