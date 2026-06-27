#include "AllParserReqModule.h"
static std::string extractAttribute(const std::string &line, const std::string &attr) {
    size_t pos = line.find(attr + "=\"");
    if (pos == std::string::npos) return "";
    pos += attr.length() + 2;
    size_t end = line.find("\"", pos);
    if(end == std::string::npos) return "";
    return line.substr(pos, end - pos);}
static int attrInt(const std::string &line, const std::string &attr, int def=0) {
    std::string val = extractAttribute(line, attr);
    if(val.empty()) return def;
    return val.empty() ? def : static_cast<int> (std::stod(val));}
static QColor col(const std::string &colorStr) {
    return (colorStr.empty() || colorStr == "none") ?  Qt::transparent : QColor(QString::fromStdString(colorStr));
}
std::vector<std::shared_ptr<GraphicsObject>> SvgParser::parse(const std::string &filename) {
    std::vector<std::shared_ptr<GraphicsObject>> objects;
    std::ifstream file(filename); std::string line;
    while (std::getline(file, line)) {
        if(line.find("<rect") != std::string::npos){
            int x = attrInt(line, "x"), y = attrInt(line, "y"), w = attrInt(line, "width"), h = attrInt(line, "height"), rx = attrInt(line, "rx", 0);
            std::string fillStr = extractAttribute(line, "fill"), strokeStr = extractAttribute(line, "stroke");
            QPoint start(x,y);QPoint end(x+w, y+h);
            if(rx == 0){
                auto rect = std::make_shared<Rectangle>(start);
                rect->setEndPoint(end);rect->setStrokeColor(col(strokeStr)); rect->setFillColor(col(fillStr)); objects.push_back(rect);
            }
            else{
                auto roundedRect = std::make_shared<RoundedRectangle>(start);
                roundedRect->setEndPoint(end); roundedRect->setRadius(rx);roundedRect->setStrokeColor(col(strokeStr)); roundedRect->setFillColor(col(fillStr)); objects.push_back(roundedRect);
            }
        }
        else if(line.find("<circle") != std::string::npos){
            int cx = attrInt(line, "cx"), cy = attrInt(line, "cy"), r = attrInt(line, "r");
            std::string fillStr = extractAttribute(line, "fill");
            std::string strokeStr = extractAttribute(line, "stroke");
            QPoint start(cx,cy); QPoint end(cx+r,cy);
            auto circle = std::make_shared<Circle>(start);
            circle->setEdgePoint(end); circle->setStrokeColor(col(strokeStr)); circle->setFillColor(col(fillStr));objects.push_back(circle);
        }
        else if(line.find("<line") != std::string::npos){
            int x1 = attrInt(line, "x1"), y1 = attrInt(line, "y1"), x2 = attrInt(line, "x2"), y2 = attrInt(line, "y2");
            std::string strokeStr = extractAttribute(line, "stroke");
            auto lineObj = std::make_shared<Line>(QPoint(x1,y1));
            lineObj->setEndPoint(QPoint(x2,y2)); lineObj->setStrokeColor(col(strokeStr)); objects.push_back(lineObj);
        }
        else if(line.find("<polyline") != std::string::npos){
            auto freehand = std::make_shared<Freehand>();
            std::string strokeStr = extractAttribute(line, "stroke");
            if(!strokeStr.empty()) freehand->setStrokeColor(QColor(QString::fromStdString(strokeStr)));
            std::string pointsStr = extractAttribute(line, "points");
            std::stringstream ss(pointsStr);
            std::string pointPair;
            while(ss >> pointPair){
                size_t comma = pointPair.find(',');
                int px = std::stoi(pointPair.substr(0, comma)), py = std::stoi(pointPair.substr(comma + 1));
                freehand->addPoint(QPoint(px,py));
            }
            objects.push_back(freehand);
        }
        else if(line.find("<text") != std::string::npos){
            int x = attrInt(line, "x"), y = attrInt(line, "y"), fontSize = 16;
            std::string fs = extractAttribute(line, "font-size");
            if(!fs.empty()) fontSize = std::stoi(fs);
            std::string fillStr = extractAttribute(line, "fill");
            size_t endPos = line.find("</text>"); size_t startPos = line.find('>');
            std::string content = line.substr(startPos + 1, endPos - startPos - 1);
            auto textObj = std::make_shared<TextObject>(QPoint(x,y), content);
            textObj->setFontSize(fontSize);textObj->setStrokeColor(col(fillStr));objects.push_back(textObj);
        }
        else if(line.find("<polygon") != std::string::npos){
            std::string strokeStr = extractAttribute(line, "stroke");
            std::string fillStr = extractAttribute(line, "fill");
            std::string pointsStr = extractAttribute(line, "points");
            std::stringstream ss(pointsStr);
            std::string pointPair;
            std::vector<QPoint> points;
            while(ss >> pointPair){
                size_t comma = pointPair.find(',');
                if(comma == std::string::npos) continue;
                int px = std::stoi(pointPair.substr(0, comma)), py = std::stoi(pointPair.substr(comma + 1));
                points.emplace_back(px,py);
            }
            if(points.size() == 6){
                double centerX = 0, centerY = 0;
                for(const auto& p : points) {centerX += p.x();centerY += p.y();}
                centerX /= 6; centerY /= 6;
                QPoint center(static_cast<int>(centerX), static_cast<int>(centerY));
                auto hexagon = std::make_shared<Hexagon>(center);
                hexagon->setEdgePoint(points[0]); hexagon->setStrokeColor(col(strokeStr)); hexagon->setFillColor(col(fillStr));objects.push_back(hexagon);
            }
        }
    }
    return objects;
}