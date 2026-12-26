add_library(LatticeCxxPlugin MODULE)

target_sources(LatticeCxxPlugin
    PRIVATE
        "${CMAKE_SOURCE_DIR}/src/Plugin.cpp"
        "${CMAKE_SOURCE_DIR}/src/CxxToolchain.cpp"
        "${CMAKE_SOURCE_DIR}/src/Object/CxxLibrary.cpp"
        "${CMAKE_SOURCE_DIR}/src/Object/CxxBinary.cpp"
    PUBLIC FILE_SET CXX_MODULES
        BASE_DIRS "${CMAKE_SOURCE_DIR}/modules"
        FILES
            "${CMAKE_SOURCE_DIR}/modules/Plugin.cppm"
            "${CMAKE_SOURCE_DIR}/modules/CxxToolchain.cppm"
            "${CMAKE_SOURCE_DIR}/modules/Object/CxxLibrary.cppm"
            "${CMAKE_SOURCE_DIR}/modules/Object/CxxBinary.cppm"
)

target_link_libraries(LatticeCxxPlugin
    PUBLIC
        lattice::Plugins
        lattice::Registry
    PRIVATE
        lattice::Object
        yaml-cpp::yaml-cpp
)
