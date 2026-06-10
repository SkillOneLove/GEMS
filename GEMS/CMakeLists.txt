add_executable(GEMS
    "main.cpp"

    "Game.h"
    "Game.cpp"

    "Board.h"
    "Board.cpp"

    "Cell.h"
    "Cell.cpp"
    "StandardCell.h"
    "StandardCell.cpp"
    "BonusCell.h"
    "BonusCell.cpp"
    "RecolorBonusCell.h"
    "RecolorBonusCell.cpp"
    "BombBonusCell.h"
    "BombBonusCell.cpp"
    "CellFactory.h"
    "CellFactory.cpp"

    "Position.h"
    "Constants.h"
    "Animations.h"
)

target_compile_features(GEMS PRIVATE cxx_std_20)

target_link_libraries(GEMS PRIVATE SFML::Graphics)

add_custom_command(TARGET GEMS POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${CMAKE_CURRENT_SOURCE_DIR}/assets"
    "$<TARGET_FILE_DIR:GEMS>/assets"
)
