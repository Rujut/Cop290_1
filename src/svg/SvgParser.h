#ifndef SVGPARSER_H
#define SVGPARSER_H

#include<string>
#include<vector>
#include<memory>

class GraphicsObject;

class SvgParser {
    public:
        static std::vector<std::shared_ptr<GraphicsObject>>
        parse(const std::string &filename);
};

#endif