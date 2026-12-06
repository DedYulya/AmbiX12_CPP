cmake_minimum_required(VERSION 3.16)
project(AmbiX12 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Макросы X-Plane SDK (версия XPLM400 для X-Plane 12)
add_definitions(-DXPLM200=1 -DXPLM210=1 -DXPLM300=1 -DXPLM301=1 -DXPLM303=1 -DXPLM400=1)

if(WIN32)
    add_definitions(-DIBM=1 -DAPL=0 -DLIN=0 -DNOMINMAX -DWIN32_LEAN_AND_MEAN)
elseif(APPLE)
    add_definitions(-DIBM=0 -DAPL=1 -DLIN=0)
elseif(UNIX)
    add_definitions(-DIBM=0 -DAPL=0 -DLIN=1)
endif()

# Собираем исходники плагина и библиотек ImGui/ImgWindow/ImGee
file(GLOB IMGUI_SOURCES
    "${CMAKE_SOURCE_DIR}/libs/imgui/*.cpp"
    "${CMAKE_SOURCE_DIR}/libs/ImgWindow/*.cpp"
    "${CMAKE_SOURCE_DIR}/libs/ImGee/*.cpp"
)

add_library(AmbiX12 SHARED
    src/main.cpp
    src/Settings.cpp
    ${IMGUI_SOURCES}
)

# Пути к заголовочным файлам (.h)
target_include_directories(AmbiX12 PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/libs/XPSDK/CHeaders/XPLM
    ${CMAKE_SOURCE_DIR}/libs/XPSDK/CHeaders/Widgets
    ${CMAKE_SOURCE_DIR}/libs/imgui
    ${CMAKE_SOURCE_DIR}/libs/ImgWindow
    ${CMAKE_SOURCE_DIR}/libs/ImGee
)

# Настройка выходного файла (.xpl вместо .dll/.so/.dylib)
set_target_properties(AmbiX12 PROPERTIES PREFIX "")
if(WIN32)
    set_target_properties(AmbiX12 PROPERTIES OUTPUT_NAME "win" SUFFIX ".xpl")
    target_link_libraries(AmbiX12 PRIVATE
        "${CMAKE_SOURCE_DIR}/libs/XPSDK/Libraries/Win/XPLM_64.lib"
        "${CMAKE_SOURCE_DIR}/libs/XPSDK/Libraries/Win/XPWidgets_64.lib"
        opengl32
    )
elseif(APPLE)
    set_target_properties(AmbiX12 PROPERTIES OUTPUT_NAME "mac" SUFFIX ".xpl")
    target_link_options(AmbiX12 PRIVATE "-undefined" "dynamic_lookup")
elseif(UNIX)
    set_target_properties(AmbiX12 PROPERTIES OUTPUT_NAME "lin" SUFFIX ".xpl")
endif()
