cmake_minimum_required(VERSION 3.10)
project(PainterApp)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)

find_package(Qt5 REQUIRED COMPONENTS Widgets)

add_executable(painter       
    src/main.cpp
    src/mainwindow.cpp
    src/mainwindow1.cpp
    src/canvas.cpp
    src/canvas1.cpp
    src/model/Freehand.cpp
    src/model/Rectangle.cpp
    src/tools/FreehandTool.cpp
    src/tools/RectangleTool.cpp
    src/svg/SvgWriter.cpp
    src/svg/SvgParser.cpp
    src/model/Circle.cpp
    src/tools/CircleTool.cpp
    src/model/Line.cpp
    src/tools/LineTool.cpp
    src/model/RoundedRectangle.cpp
    src/tools/RoundedRectangleTool.cpp
    src/model/Hexagon.cpp
    src/tools/HexagonTool.cpp
    src/model/TextObject.cpp
    src/tools/TextTool.cpp
)

target_link_libraries(painter Qt5::Widgets)
