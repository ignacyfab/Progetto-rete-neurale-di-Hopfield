#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <cstdio>
#include <cmath>

//qua bisogna aggiugnere funzione che croppa immagine a 64*64 con metodo dell'interpolazione lineare

int get_binary_value(unsigned int R, unsigned int G, unsigned int B);
std::vector<uint8_t> bl_resize(sf::Image image, unsigned int new_width,unsigned int new_heigth);

int main()
{

// Carico l'immagine
    sf::Image image;
    if(!image.loadFromFile("Images/orecchino.jpg"))
        return -1;

// Prendo le dimensioni dell'immagine 
    unsigned int width = image.getSize().x;
    unsigned int heigth = image.getSize().y;

// Converto in una misura standard 
    const int STD_WIDTH = 3000;
    const int STD_HEIGHT = 2000;



// Creo un pointer che contiene l'informazione dei pixel in RGBA e inserisco dentro un vettore
// Creo vettore con informazioni dei pixel accesi e spenti
//Nota ho messo unsigned int i nei loop for per evitare avviso di star comparando unsigned e non unsigned

    const uint8_t* pixels = image.getPixelsPtr();
    std::vector<uint8_t> data;
    std::vector<int> binary_pattern;
    std::vector<uint8_t> data_bw;
    std::vector<uint8_t> data_resized = bl_resize(image,STD_WIDTH,STD_HEIGHT);

    // Creo immagine convertita in misura standard
    sf::Image image_bl;
    image_bl.create(STD_WIDTH,STD_HEIGHT,data_resized.data());
    image_bl.saveToFile("Images/orecchino_bl.jpg");

    for(unsigned int i =0; i < width*heigth*4; ++i){
        data.push_back(pixels[i]);
    }
    for(unsigned int i =0; i < data.size(); i+=4){
        unsigned int R = static_cast<int>(data[i]);
        unsigned int G = static_cast<int>(data[i+1]);
        unsigned int B = static_cast<int>(data[i+2]);
        binary_pattern.push_back(get_binary_value(R,G,B));
    }

    for(int binary_value : binary_pattern){
        uint8_t colour = (binary_value == 1) ? 255 : 0;
        data_bw.push_back(colour);
        data_bw.push_back(colour);
        data_bw.push_back(colour);
        data_bw.push_back(255);

    }

    sf::Image image_bw;
    image_bw.create(width, heigth, data_bw.data());
    image_bw.saveToFile("Images/orecchino_bw.jpg");

    return 0;
}

int get_binary_value(unsigned int R, unsigned int G, unsigned int B){
    if((R+G+B)/3<127){
        return -1;
    }
    else{
        return 1;
    }
}

std::vector<uint8_t> bl_resize(sf::Image image, unsigned int new_width,unsigned int new_heigth){

std::vector<uint8_t> data_resized;
unsigned int original_width = image.getSize().x;
unsigned int original_heigth = image.getSize().y;
double width_scale_factor = original_width/static_cast<double>(new_width);
double heigth_scale_factor = original_heigth/static_cast<double>(new_heigth);
for(unsigned int i=0; i<new_heigth;i++){
    for(unsigned int j=0;j<new_width;j++){
        double x = i*heigth_scale_factor;
        double y = j*width_scale_factor;
        double x_floor = std::floor(x);
        double x_ceil = std::min(static_cast<double>(original_heigth-1),std::ceil(x));
        double y_floor = std::floor(y);
        double y_ceil = std::min(static_cast<double>(original_width-1),std::ceil(y));


        if((x_ceil == x_floor) && (y_ceil==y_floor)){
            uint8_t q_r = image.getPixel(static_cast<int>(y),static_cast<int>(x)).r;
            uint8_t q_g = image.getPixel(static_cast<int>(y),static_cast<int>(x)).r;
            uint8_t q_b = image.getPixel(static_cast<int>(y),static_cast<int>(x)).r;
            uint8_t q_a = image.getPixel(static_cast<int>(y),static_cast<int>(x)).r;
            data_resized.push_back(q_r);
            data_resized.push_back(q_g);
            data_resized.push_back(q_b);
            data_resized.push_back(q_a);

        }
        else if (x_ceil == x_floor)
        {
            sf::Color q_1 = image.getPixel(static_cast<int>(y_floor),static_cast<int>(x));
            sf::Color q_2 = image.getPixel(static_cast<int>(y_ceil),static_cast<int>(x));
            uint8_t q_r = q_1.r*(y_ceil-y)+q_2.r*(y-y_floor);
            uint8_t q_g = q_1.g*(y_ceil-y)+q_2.g*(y-y_floor);
            uint8_t q_b = q_1.b*(y_ceil-y)+q_2.b*(y-y_floor);
            uint8_t q_a = q_1.a*(y_ceil-y)+q_2.a*(y-y_floor);
            data_resized.push_back(q_r);
            data_resized.push_back(q_g);
            data_resized.push_back(q_b);
            data_resized.push_back(q_a);

        }
        else if (y_ceil == y_floor)
        {
            sf::Color q_1 = image.getPixel(static_cast<int>(y),int(x_floor));
            sf::Color q_2 = image.getPixel(static_cast<int>(y),int(x_ceil));
            uint8_t q_r = q_1.r*(x_ceil-x)+q_2.r*(x-x_floor);
            uint8_t q_g = q_1.r*(x_ceil-x)+q_2.r*(x-x_floor);
            uint8_t q_b = q_1.r*(x_ceil-x)+q_2.r*(x-x_floor);
            uint8_t q_a = q_1.r*(x_ceil-x)+q_2.r*(x-x_floor);
            data_resized.push_back(q_r);
            data_resized.push_back(q_g);
            data_resized.push_back(q_b);
            data_resized.push_back(q_a);

        }
        else{
        sf::Color v_1 = image.getPixel(y_floor, x_floor);
        sf::Color v_2 = image.getPixel(y_floor, x_ceil);
        sf::Color v_3 = image.getPixel(y_ceil, x_floor);
        sf::Color v_4 = image.getPixel(y_ceil, x_ceil);
        
        uint8_t q_r = (v_1.r*(x_ceil-x) + v_2.r*(x-x_floor))*(y_ceil-y)+(v_3.r*(x_ceil-x)+v_4.r*(x-x_floor))*(y-y_floor);
        uint8_t q_g = (v_1.g*(x_ceil -x) + v_2.g*(x-x_floor))*(y_ceil-y)+(v_3.g*(x_ceil-x)+v_4.g*(x-x_floor))*(y-y_floor);
        uint8_t q_b = (v_1.b*(x_ceil -x) + v_2.b*(x-x_floor))*(y_ceil-y)+(v_3.b*(x_ceil-x)+v_4.b*(x-x_floor))*(y-y_floor);
        uint8_t q_a = (v_1.a*(x_ceil -x) + v_2.a*(x-x_floor))*(y_ceil-y)+(v_3.a*(x_ceil-x)+v_4.a*(x-x_floor))*(y-y_floor);

        data_resized.push_back(q_r);
        data_resized.push_back(q_g);
        data_resized.push_back(q_b);
        data_resized.push_back(q_a);
        }



    }
}
return data_resized;
}