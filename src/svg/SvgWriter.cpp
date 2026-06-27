#include "SvgWriter.h"
#include "../model/GraphicsObject.h"
#include<fstream>

void SvgWriter::write(const std::string &filename, 
    const std::vector<std::shared_ptr<GraphicsObject>> &objects) {
    std::ofstream file(filename);
    file<< "<svg xmlns=\"http://www.w3.org/2000/svg\" "
        << "version=\"1.1\" "
        << "width=\"800\" height=\"600\" "
        << "viewBox=\"0 0 800 600\">\n";
    for(const auto &obj : objects){
        file << obj->toSvg();
    }
    file << "</svg>\n";
    file.close();
}