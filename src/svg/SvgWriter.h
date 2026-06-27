#ifndef SVGWRITER_H
#define SVGWRITER_H

#include<vector>
#include<string>
#include<memory>

class GraphicsObject;

class SvgWriter {
    public:
        static void write(const std::string &filename, 
            const std::vector<std::shared_ptr<GraphicsObject>> &objects);
};

#endif